/**
 * @file IntegrationHubWrapper.h
 * @brief This file contains the C-style wrapper function declarations for the Integration Hub library.
 *
 * The Integration Hub library is used to integrate desktop applications with
 * Beko fiscal devices (X30TR and 300TR) on 64-bit Linux systems.
 * This wrapper provides a C interface to the underlying C++ library,
 * allowing it to be used from other languages or in C-based projects.
 */
#pragma once
#include <string>

/**
 * @brief An opaque pointer representing a connection to the Integration Hub.
 *
 * This is a forward declaration. The actual implementation is hidden from the user of the library.
 * It holds all the necessary context for a communication session.
 */
typedef void ConnectionWrapper;

/**
 * @brief Callback function pointer type for receiving serial data.
 * @param tag An integer tag associated with the data.
 * @param data The serial data received, typically in JSON format.
 */
typedef void(*SerialInCallback)(int, std::string);

/**
 * @brief Callback function pointer type for device state changes.
 * @param state The new state of the device (true for connected, false for disconnected).
 * @param deviceId The identifier of the device whose state has changed.
 */
typedef void(*DeviceStateCallback)(bool, std::string);

/**
 * @brief Creates and initializes a communication session with the Integration Hub.
 * @param companyName The name of the company using the integration.
 * @return A pointer to a ConnectionWrapper object on success, nullptr on failure.
 */
extern "C" ConnectionWrapper* createCommunication(std::string companyName);

/**
 * @brief Deletes a communication session and frees associated resources.
 * @param ptr A pointer to the ConnectionWrapper object to be deleted.
 */
extern "C" void deleteCommunication(ConnectionWrapper* ptr);

/**
 * @brief Attempts to reconnect the communication session.
 * @param ptr A pointer to the ConnectionWrapper object.
 */
extern "C" void reconnect(ConnectionWrapper* ptr);

/**
 * @brief Gets the index of the currently active fiscal device.
 *
 * This can be used to differentiate between connected devices, for example:
 * 0: X30TR
 * 1: 300TR
 *
 * @param ptr A pointer to the ConnectionWrapper object.
 * @return The index of the active device.
 */
extern "C" int getActiveDeviceIndex(ConnectionWrapper* ptr);

/**
 * @brief Sends a basket of items to the fiscal device.
 * @param ptr A pointer to the ConnectionWrapper object.
 * @param jsonData A JSON string representing the basket.
 * @return An integer status code indicating the result of the operation.
 */
extern "C" int sendBasket(ConnectionWrapper* ptr, std::string jsonData);

/**
 * @brief Sends a payment to the fiscal device.
 *
 * Note: This functionality may be specific to certain device models (e.g., 300TR).
 *
 * @param ptr A pointer to the ConnectionWrapper object.
 * @param jsonData A JSON string representing the payment.
 * @return An integer status code indicating the result of the operation.
 */
extern "C" int sendPayment(ConnectionWrapper* ptr, std::string jsonData);

/**
 * @brief Sends custom action to the fiscal device.
 * @param ptr A pointer to the ConnectionWrapper object.
 * @param jsonData A JSON string representing the action data.
 * @return An integer status code indicating the result of the operation.
 */
extern "C" int sendPayment(ConnectionWrapper* ptr, std::string jsonData);

/**
 * @brief Retrieves fiscal information from the device.
 * @param ptr A pointer to the ConnectionWrapper object.
 * @return A string containing fiscal information, typically in JSON format.
 */
extern "C" std::string getFiscalInfo(ConnectionWrapper* ptr);

/**
 * @brief Sets a callback function for handling incoming serial data.
 * @param ptr A pointer to the ConnectionWrapper object.
 * @param callback The function to be called when serial data is received.
 */
extern "C" void setSerialInCallback(ConnectionWrapper* ptr, SerialInCallback callback);

/**
 * @brief Sets a callback function for handling device state changes.
 * @param ptr A pointer to the ConnectionWrapper object.
 * @param callback The function to be called when the device state changes.
 */
extern "C" void setDeviceStateCallback(ConnectionWrapper* ptr, DeviceStateCallback callback);
