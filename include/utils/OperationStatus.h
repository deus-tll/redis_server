/**
 * @file OperationStatus.h
 * @brief Defines the OperationStatus enum for reporting outcomes of database operations.
 *
 * This file provides an enumeration that specifies the possible results of certain
 * Redis database operations, particularly those that might fail due to specific
 * conditions like a key not being found or an index being out of bounds.
 */

#ifndef OPERATION_STATUS_H
#define OPERATION_STATUS_H

/**
 * @enum OperationStatus
 * @brief Specifies the outcome of certain Redis database operations.
 *
 * This enum is used to provide more detailed feedback than a simple boolean
 * for operations that can fail in multiple distinct ways (e.g., key not found,
 * index out of range).
 */
enum class OperationStatus {
    OK,                ///< @brief The operation completed successfully.
    KEY_NOT_FOUND,     ///< @brief The specified key does not exist in the database.
    INDEX_OUT_OF_RANGE ///< @brief The provided index is outside the valid range for the list or other indexed structure.
};

#endif