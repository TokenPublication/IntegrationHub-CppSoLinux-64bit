#include <string>
#include <iostream>
#include <vector>
#include "IntegrationHubWrapper.h"

// these 2 are just to keep app alive
#include <chrono>
#include <thread>

#include <iostream>
#include <string>
#include <iconv.h>
#include <cstring>
#include <cstdlib>

std::string utf8_to_iso8859_9(const std::string &utf8)
{
    iconv_t cd = iconv_open("ISO-8859-9", "UTF-8");
    if (cd == (iconv_t)-1) {
        throw std::runtime_error("iconv_open failed");
    }

    size_t inBytes = utf8.size();
    size_t outBytes = inBytes * 2; // allocate more than enough
    std::string out(outBytes, '\0');

    char *inBuf = const_cast<char*>(utf8.c_str());
    char *outBuf = &out[0];

    size_t inLeft = inBytes;
    size_t outLeft = outBytes;

    if (iconv(cd, &inBuf, &inLeft, &outBuf, &outLeft) == (size_t)-1) {
        iconv_close(cd);
        throw std::runtime_error("iconv conversion failed");
    }

    iconv_close(cd);

    out.resize(outBytes - outLeft); // trim
    return out;
}


ConnectionWrapper* communication;


void sendBasketTest(ConnectionWrapper* communication, int activeDevice) {
    if (activeDevice == 0) { // X30TR
        int basketResult = sendBasket(communication , "{\n  \"basketID\": \"a123ca24-ca2c-401c-8134-f0de2ec25c25\",\n  \"documentType\": 9008,\n  \"customerInfo\": {\n    \"taxID\": \"11111111111\"\n  },\n  \"items\": [\n    {\n      \"name\": \"�LA�\",\n      \"price\": 1000,\n      \"quantity\": 1000,\n      \"sectionNo\": 2,\n      \"taxPercent\": 2000,\n      \"type\": 0\n    }\n  ],\n  \"taxFreeAmount\": 5000,\n  \"paymentItems\": [\n    {\n      \"amount\": 6000,\n      \"description\": \"Cash\",\n      \"type\": 1\n    }\n  ]\n}");
        std::cout << "basketResult: " << basketResult << std::endl;;
    } else if (activeDevice == 1) { // 300TR
        std::string basket_utf8 = "{\n  \"basketID\": \"a123ca24-ca2c-401c-8134-f0de2ec25c25\",\n  \"documentType\": 0,\n  \"customerInfo\": {\n    \"taxID\": \"11111111111\"\n  },\n  \"items\": [\n    {\n      \"name\": \"İLAÇ\",\n      \"price\": 1000,\n      \"quantity\": 1000,\n      \"sectionNo\": 1,\n      \"taxPercent\": 1000,\n      \"type\": 0\n    }\n  ],\n  \"taxFreeAmount\": 5000\n}";
        std::string basket_latin_9 = utf8_to_iso8859_9(basket_utf8);
        int basketResult = sendBasket(communication , basket_latin_9);
        std::cout << "basketResult: " << basketResult << std::endl;;
    }
}

void sendPaymentTest(ConnectionWrapper* communication, int activeDevice) {
    if (activeDevice == 1) { // 300TR
        int paymentResult = sendPayment(communication, "{\"amount\":6000,\"description\":\"Nakit\",\"type\":1}");
        std::cout << "paymentResult: " << paymentResult << std::endl;;
    }
}

void setSerialInCallbackTest(int tag, std::string data) {
    std::cout << "Serial In Callback Result In Test: \n" << data << std::endl;
    if (tag == 1) // Basket
    {
        std::cout << "sendPaymentTest will be executed" << std::endl;
        std::thread t([](){
            std::this_thread::sleep_for(std::chrono::seconds(3));
            sendPaymentTest(communication, 1);
        });
        t.detach();
    }
    else if (tag == 3) // sale info
    {
        std::cout << "sendBasketTest will be executed" << std::endl;
        std::thread t([](){
            sendBasketTest(communication, 1);
        });
        t.detach();
    }
}

void setDeviceStateCallbackTest(bool state, std::string deviceId) {
    std::cout << "Device State Callback Result In Test: \n" << deviceId << std::endl;
}

void endlessBasketPaymentTest() {
    const std::string companyName = "TokenLinuxTest";
    communication = createCommunication(companyName);
    setSerialInCallback(communication, setSerialInCallbackTest);
    setDeviceStateCallback(communication, setDeviceStateCallbackTest);

    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    int activeDevice = -1;
    while (true)
    {
        activeDevice = getActiveDeviceIndex(communication);
        std::cout << "activeDevice " << activeDevice << std::endl;
        if (activeDevice == 1) break;

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    getFiscalInfo(communication);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    sendBasketTest(communication, activeDevice);

    // Keep the app awake
    std::this_thread::sleep_for(std::chrono::seconds(10000));
}

int main() {
    std::thread _thread(endlessBasketPaymentTest);
    _thread.join();
}