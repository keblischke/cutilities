/**
 * @file include/types/byte.h
 * @brief Defines the byte type used for raw storage.
 */

#ifndef CUTILITIES_TYPES_BYTE_H
#define CUTILITIES_TYPES_BYTE_H

/**
 * @brief One addressable byte of storage.
 *
 * `byte` can be used to inspect the object representation of any C object. A byte occupies
 * one unit of `sizeof` and contains `CHAR_BIT` bits, which may differ from eight on
 * some platforms.
 */
typedef unsigned char byte;

#endif
