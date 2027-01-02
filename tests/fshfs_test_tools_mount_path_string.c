/*
 * Tools mount_path_string functions test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_libcerror.h"
#include "fshfs_test_libcpath.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/mount_path_string.h"

#if defined( WINAPI ) || defined( __MINGW32__ )
#define ESCAPE_CHARACTER (system_character_t) '^'
#else
#define ESCAPE_CHARACTER (system_character_t) '\\'
#endif

/* Tests the mount_path_string_copy_hexadecimal_to_integer_32_bit function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit(
     void )
{
	system_character_t error_string[ 5 ] = { '2', '0', 'Z', '8', 0 };
	system_character_t string[ 5 ]       = { '2', '0', '2', '8', 0 };
	libcerror_error_t *error             = NULL;
	uint32_t value_32bit                 = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x2028 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          NULL,
	          4,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          0,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          (size_t) SSIZE_MAX + 1,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          error_string,
	          4,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_path_string_copy_from_file_entry_path function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_path_string_copy_from_file_entry_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t file_entry_path3[ 5 ] = { 't', 'e', 0x2028, 't', 0 };
	system_character_t file_entry_path4[ 5 ] = { 't', 'e', '\\', 't', 0 };
	system_character_t file_entry_path5[ 5 ] = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]   = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ]  = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t expected_path4[ 8 ]   = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
	system_character_t expected_path5[ 6 ]   = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t file_entry_path3[ 7 ] = { 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t file_entry_path4[ 5 ] = { 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	system_character_t file_entry_path5[ 5 ] = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]   = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ]  = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
#if defined( WINAPI ) || defined( __MINGW32__ )
	system_character_t expected_path4[ 8 ]   = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
#else
	system_character_t expected_path4[ 8 ]   = { 't', 'e', ESCAPE_CHARACTER, 'x', '2', 'f', 't', 0 };
#endif
	system_character_t expected_path5[ 6 ]   = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	system_character_t file_entry_path1[ 5 ] = { 't', 'e', 's', 't', 0 };
	system_character_t file_entry_path2[ 5 ] = { 't', 'e', 0x03, 't', 0 };
	system_character_t expected_path1[ 5 ]   = { 't', 'e', 's', 't', 0 };
	libcerror_error_t *error                 = NULL;
	system_character_t *path                 = NULL;
	size_t path_size                         = 0;
	int result                               = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path1,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path1,
	          5 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path2,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path2,
	          8 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path3,
	          4,
	          &error );
#else
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path3,
	          6,
	          &error );
#endif
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );
#else
	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 61 );
#endif
	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path3,
	          14 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path4,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path4,
	          8 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path5,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path5,
	          6 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_from_file_entry_path(
	          NULL,
	          &path_size,
	          file_entry_path1,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          NULL,
	          file_entry_path1,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          NULL,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path1,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path1,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_path_string_copy_to_file_entry_path function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_path_string_copy_to_file_entry_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t expected_file_entry_path3[ 6 ] = { LIBFSHFS_SEPARATOR, 't', 'e', 0x2028, 't', 0 };
	system_character_t expected_file_entry_path4[ 6 ] = { LIBFSHFS_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]                     = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]                    = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]                     = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t expected_file_entry_path3[ 8 ] = { LIBFSHFS_SEPARATOR, 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t expected_file_entry_path4[ 6 ] = { LIBFSHFS_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]                     = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]                    = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]                     = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif

	system_character_t expected_file_entry_path1[ 6 ] = { LIBFSHFS_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t expected_file_entry_path2[ 6 ] = { LIBFSHFS_SEPARATOR, 't', 'e', 0x03, 't', 0 };
	system_character_t expected_file_entry_path5[ 6 ] = { LIBFSHFS_SEPARATOR, 't', 'e', LIBFSHFS_SEPARATOR, 't', 0 };
	system_character_t path1[ 6 ]                     = { LIBCPATH_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t path5[ 6 ]                     = { LIBCPATH_SEPARATOR, 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	libcerror_error_t *error                          = NULL;
	system_character_t *file_entry_path               = NULL;
	size_t file_entry_path_size                       = 0;
	int result                                        = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_to_file_entry_path(
	          path1,
	          5,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry_path",
	 file_entry_path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "file_entry_path_size",
	 file_entry_path_size,
	 (size_t) 6 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          file_entry_path,
	          expected_file_entry_path1,
	          6 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_entry_path );

	file_entry_path = NULL;

	result = mount_path_string_copy_to_file_entry_path(
	          path2,
	          8,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry_path",
	 file_entry_path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "file_entry_path_size",
	 file_entry_path_size,
	 (size_t) 9 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          file_entry_path,
	          expected_file_entry_path2,
	          6 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_entry_path );

	file_entry_path = NULL;

	result = mount_path_string_copy_to_file_entry_path(
	          path3,
	          14,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry_path",
	 file_entry_path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "file_entry_path_size",
	 file_entry_path_size,
	 (size_t) 15 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = memory_compare(
	          file_entry_path,
	          expected_file_entry_path3,
	          6 );
#else
	result = memory_compare(
	          file_entry_path,
	          expected_file_entry_path3,
	          8 );
#endif
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_entry_path );

	file_entry_path = NULL;

	result = mount_path_string_copy_to_file_entry_path(
	          path4,
	          6,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry_path",
	 file_entry_path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "file_entry_path_size",
	 file_entry_path_size,
	 (size_t) 7 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          file_entry_path,
	          expected_file_entry_path4,
	          6 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_entry_path );

	file_entry_path = NULL;

	result = mount_path_string_copy_to_file_entry_path(
	          path5,
	          6,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry_path",
	 file_entry_path );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "file_entry_path_size",
	 file_entry_path_size,
	 (size_t) 7 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          file_entry_path,
	          expected_file_entry_path5,
	          6 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_entry_path );

	file_entry_path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_to_file_entry_path(
	          NULL,
	          5,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path1,
	          0,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path1,
	          (size_t) SSIZE_MAX + 1,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path1,
	          5,
	          NULL,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path1,
	          5,
	          &file_entry_path,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( file_entry_path != NULL )
	{
		memory_free(
		 file_entry_path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests mount_path_string escape sequence and allocation error cases
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_path_string_escape_errors(
     void )
{
	system_character_t path_short_x_escape[ 6 ]          = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'x', '0', 0 };
	system_character_t path_invalid_x_escape[ 7 ]        = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'x', 'Z', 'Z', 0 };
	system_character_t path_oob_x_escape[ 7 ]            = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'x', '4', '1', 0 };
	system_character_t path_short_u_escape[ 7 ]          = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', '0', '0', 0 };
	system_character_t path_invalid_u_escape[ 13 ]       = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', 'Z', 'Z', 'Z', 'Z', 'Z', 'Z', 'Z', 'Z', 0 };
	system_character_t path_oob_u_escape[ 13 ]           = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '0', '0', '4', '1', 0 };
	system_character_t path_invalid_escape[ 5 ]          = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'q', 0 };
	system_character_t path_trailing_escape[ 4 ]         = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 0 };
#if defined( HAVE_FSHFS_TEST_MEMORY )
	system_character_t path_valid[ 6 ]                   = { LIBCPATH_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t fe_path_valid[ 6 ]                = { LIBFSHFS_SEPARATOR, 't', 'e', 's', 't', 0 };
#endif
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t path_invalid_unicode[ 5 ]         = { LIBCPATH_SEPARATOR, 't', 'e', 0xd800, 0 };
	system_character_t fe_path_invalid_unicode[ 5 ]      = { LIBFSHFS_SEPARATOR, 't', 'e', 0xd800, 0 };
#else
	system_character_t path_invalid_unicode[ 7 ]         = { LIBCPATH_SEPARATOR, 't', 'e', (system_character_t) 0xed, (system_character_t) 0xa0, (system_character_t) 0x80, 0 };
	system_character_t fe_path_invalid_unicode[ 7 ]      = { LIBFSHFS_SEPARATOR, 't', 'e', (system_character_t) 0xed, (system_character_t) 0xa0, (system_character_t) 0x80, 0 };
#endif

	libcerror_error_t *error            = NULL;
	system_character_t *file_entry_path = NULL;
	system_character_t *path            = NULL;
	size_t file_entry_path_size         = 0;
	size_t path_size                    = 0;
	int result                          = 0;

	/* Test invalid escape sequences in copy_to_file_entry_path
	 */
	result = mount_path_string_copy_to_file_entry_path(
	          path_short_x_escape,
	          5,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path_invalid_x_escape,
	          6,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path_oob_x_escape,
	          6,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path_short_u_escape,
	          6,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path_invalid_u_escape,
	          12,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path_oob_u_escape,
	          12,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path_invalid_escape,
	          4,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_file_entry_path(
	          path_trailing_escape,
	          3,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test invalid unicode sequences
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = mount_path_string_copy_to_file_entry_path(
	          path_invalid_unicode,
	          4,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );
#else
	result = mount_path_string_copy_to_file_entry_path(
	          path_invalid_unicode,
	          6,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );
#endif
	if( result == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	else if( file_entry_path != NULL )
	{
		memory_free(
		 file_entry_path );

		file_entry_path = NULL;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          fe_path_invalid_unicode,
	          4,
	          &error );
#else
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          fe_path_invalid_unicode,
	          6,
	          &error );
#endif
	if( result == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	else if( path != NULL )
	{
		memory_free(
		 path );

		path = NULL;
	}
#if defined( HAVE_FSHFS_TEST_MEMORY )
	/* Test malloc failures
	 */
	fshfs_test_malloc_attempts_before_fail = 0;

	result = mount_path_string_copy_to_file_entry_path(
	          path_valid,
	          5,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	if( fshfs_test_malloc_attempts_before_fail != -1 )
	{
		fshfs_test_malloc_attempts_before_fail = -1;

		if( file_entry_path != NULL )
		{
			memory_free(
			 file_entry_path );

			file_entry_path = NULL;
		}
	}
	else
	{
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	fshfs_test_malloc_attempts_before_fail = 0;

	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          fe_path_valid,
	          5,
	          &error );

	if( fshfs_test_malloc_attempts_before_fail != -1 )
	{
		fshfs_test_malloc_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( file_entry_path != NULL )
	{
		memory_free(
		 file_entry_path );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( WINAPI ) && !defined( __MINGW32__ )

/* Tests the mount_path_string_copy_from_file_entry_path function with characters that are escaped
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_path_string_copy_escaped_characters(
     void )
{
	/* "a", U+2028, U+e000, U+fdd0, "\", 0 and "b"
	 */
	const char file_entry_path[ 14 ] = {
		'a', (char) 0xe2, (char) 0x80, (char) 0xa8, (char) 0xee, (char) 0x80, (char) 0x80,
		(char) 0xef, (char) 0xb7, (char) 0x90, '\\', 0, 'b', 0 };
	const char *expected_path       = "a\\U00002028\\U0000e000\\U0000fdd0\\\\";

	libcerror_error_t *error        = NULL;
	system_character_t *path        = NULL;
	system_character_t *result_path = NULL;
	size_t path_size                = 0;
	size_t result_path_size         = 0;
	uint32_t value_32bit            = 0;
	int result                      = 0;

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          "abcdef",
	          6,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x00abcdefUL );

	/* The path ends at the first end of string character
	 */
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          file_entry_path,
	          13,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          path,
	          expected_path,
	          narrow_string_length(
	           expected_path ) + 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test an absolute path is required to copy back
	 */
	result = mount_path_string_copy_to_file_entry_path(
	          path,
	          narrow_string_length(
	           path ),
	          &result_path,
	          &result_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "result_path",
	 result_path );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memory_free(
	 path );

	path = NULL;

	/* Test an escaped surrogate character
	 */
	result = mount_path_string_copy_to_file_entry_path(
	          "/\\U0000d800",
	          11,
	          &result_path,
	          &result_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "result_path",
	 result_path );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( result_path != NULL )
	{
		memory_free(
		 result_path );
	}
	return( 0 );
}

/* Tests the mount_path_string functions with escaped characters and sizes that are not supported
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_path_string_unsupported_values(
     void )
{
	const char *paths[ 9 ] = {
		"/\\U00002028", "/\\U0000e000", "/\\U0000f8ff", "/\\U0000fdd0", "/\\U0000fffe",
		"/\\U000f0000", "/\\U000ffffd", "/\\U00100000", "/\\U0010fffd" };

	libcerror_error_t *error    = NULL;
	char *file_entry_path       = NULL;
	char *path                  = NULL;
	size_t file_entry_path_size = 0;
	size_t path_size            = 0;
	int result                  = 0;
	int test_number             = 0;

	/* Each escaped character has to be escaped in the same way again
	 */
	for( test_number = 0;
	     test_number < 9;
	     test_number++ )
	{
		result = mount_path_string_copy_to_file_entry_path(
		          paths[ test_number ],
		          11,
		          &file_entry_path,
		          &file_entry_path_size,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Skip the leading separator, which would be escaped as well
		 */
		result = mount_path_string_copy_from_file_entry_path(
		          &path,
		          &path_size,
		          &( file_entry_path[ 1 ] ),
		          narrow_string_length(
		           &( file_entry_path[ 1 ] ) ),
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = narrow_string_compare(
		          path,
		          &( paths[ test_number ][ 1 ] ),
		          11 );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 path );

		path = NULL;

		memory_free(
		 file_entry_path );

		file_entry_path = NULL;
	}
	/* A character that does not need to be escaped is not supported
	 */
	result = mount_path_string_copy_to_file_entry_path(
	          "/\\U00000041",
	          11,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry_path",
	 file_entry_path );

	/* Each character can be escaped into 10 characters
	 */
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          "a",
	          (size_t) SSIZE_MAX / 5,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	/* Test a path size that exceeds the maximum
	 */
	result = mount_path_string_copy_from_file_entry_path(
	          &path,
	          &path_size,
	          "a",
	          (size_t) SSIZE_MAX,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "path",
	 path );

	result = mount_path_string_copy_to_file_entry_path(
	          "/",
	          (size_t) SSIZE_MAX,
	          &file_entry_path,
	          &file_entry_path_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry_path",
	 file_entry_path );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry_path != NULL )
	{
		memory_free(
		 file_entry_path );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	return( 0 );
}

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( WINAPI ) && !defined( __MINGW32__ ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSHFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSHFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSHFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSHFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSHFS_TEST_UNREFERENCED_PARAMETER( argv )

	FSHFS_TEST_RUN(
	 "mount_path_string_copy_hexadecimal_to_integer_32_bit",
	 fshfs_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit )

	FSHFS_TEST_RUN(
	 "mount_path_string_copy_from_file_entry_path",
	 fshfs_test_tools_mount_path_string_copy_from_file_entry_path )

	FSHFS_TEST_RUN(
	 "mount_path_string_copy_to_file_entry_path",
	 fshfs_test_tools_mount_path_string_copy_to_file_entry_path );

	FSHFS_TEST_RUN(
	 "mount_path_string_escape_errors",
	 fshfs_test_tools_mount_path_string_escape_errors );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( WINAPI ) && !defined( __MINGW32__ )

	FSHFS_TEST_RUN(
	 "mount_path_string_copy_escaped_characters",
	 fshfs_test_tools_mount_path_string_copy_escaped_characters );

	FSHFS_TEST_RUN(
	 "mount_path_string_unsupported_values",
	 fshfs_test_tools_mount_path_string_unsupported_values );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

