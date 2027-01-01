/*
 * Tools info_handle type test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_data.h"
#include "fshfs_test_function_hooks.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_rwlock.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/info_handle.h"

/* Tests the info_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          &value_64bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12345 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+42" ),
	          4,
	          &value_64bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 42 );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-10" ),
	          4,
	          &value_64bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -10 );

	/* Test error cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123456789012345678901234" ),
	          25,
	          &value_64bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12x4" ),
	          5,
	          &value_64bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	info_handle = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSHFS_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		fshfs_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSHFS_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = info_handle_free(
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests info_handle formatting helpers and full HFS+ volume operations
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_info_handle_operations(
     void )
{
	char md5_string[ 64 ];
	system_character_t control_name[ 6 ] = { 'a', 0x01, 'b', 0x7f, 'c', 0 };
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t bad_unicode[ 3 ]  = { 'a', 0xd800, 0 };
#else
	system_character_t bad_unicode[ 5 ]  = { 'a', (system_character_t) 0xed, (system_character_t) 0xa0, (system_character_t) 0x80, 0 };
#endif

	const system_character_t *bodyfile_name = _SYSTEM_STRING( "fshfs_test_tools_info_bodyfile.txt" );
	const system_character_t *image_name    = _SYSTEM_STRING( "fshfs_test_tools_info_handle.hfs" );
	const system_character_t *notify_name   = _SYSTEM_STRING( "fshfs_test_tools_info_notify.log" );
	FILE *notify_stream                     = NULL;
	info_handle_t *info_handle              = NULL;
	info_handle_t *unopened_handle          = NULL;
	libcerror_error_t *error                = NULL;
	libfshfs_file_entry_t *file_entry       = NULL;
	int result                              = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int test_number                         = 0;
#endif

	/* Write synthetic HFS+ image to temporary file
	 */
	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          image_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 notify_name,
	                 FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	/* Initialize info_handle with calculate_md5 = 1
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test set_volume_offset
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "bad" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test name_value_fprint
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_name_value_fprint(
	          info_handle,
	          control_name,
	          5,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          9,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "hello.txt" ),
	          (size_t) SSIZE_MAX,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_name_value_fprint(
	          info_handle,
	          bad_unicode,
	          2,
	          &error );
#else
	result = info_handle_name_value_fprint(
	          info_handle,
	          bad_unicode,
	          4,
	          &error );
#endif
	if( result == -1 )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_FSHFS_TEST_MEMORY )
	fshfs_test_malloc_attempts_before_fail = 0;

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	if( fshfs_test_malloc_attempts_before_fail != -1 )
	{
		fshfs_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Test hfs_time_value_fprint and posix_time_in_seconds_value_fprint
	 */
	result = info_handle_hfs_time_value_fprint(
	          info_handle,
	          "Creation time",
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_hfs_time_value_fprint(
	          info_handle,
	          "Creation time",
	          0xd0000011UL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_hfs_time_value_fprint(
	          NULL,
	          "Creation time",
	          0xd0000011UL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_posix_time_in_seconds_value_fprint(
	          info_handle,
	          "Added time",
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_seconds_value_fprint(
	          info_handle,
	          "Added time",
	          0x50000001L,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_seconds_value_fprint(
	          NULL,
	          "Added time",
	          0x50000001L,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_hfs_time_value_fprint(
	          info_handle,
	          NULL,
	          0xd0000011UL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_posix_time_in_seconds_value_fprint(
	          info_handle,
	          NULL,
	          0x50000001L,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_hfs_time_value_fprint(
		          info_handle,
		          "Creation time",
		          0xd0000011UL,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_posix_time_in_seconds_value_fprint(
		          info_handle,
		          "Added time",
		          0x50000001L,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Test unopened handle error paths
	 */
	result = info_handle_initialize(
	          &unopened_handle,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	unopened_handle->notify_stream = notify_stream;

	result = info_handle_volume_fprint(
	          unopened_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint(
	          unopened_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_identifier(
	          unopened_handle,
	          2,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_entry_fprint_by_path(
	          unopened_handle,
	          _SYSTEM_STRING( "/" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          unopened_handle,
	          _SYSTEM_STRING( "/nonexistent_fshfs_dir_xyz/bodyfile.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          unopened_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open_input(
		          unopened_handle,
		          image_name,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			info_handle_close_input(
			 unopened_handle,
			 NULL );

			break;
		}
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	result = info_handle_free(
	          &unopened_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_input error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          image_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_fshfs_info_file.hfs" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_input regular case
	 */
	result = info_handle_open_input(
	          info_handle,
	          image_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test volume_fprint
	 */
	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entries_fprint
	 */
	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entries_fprint(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entry_fprint_by_identifier (root, file, symlink, subdir, compressed, missing)
	 */
	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          2,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          18,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          20,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          999999UL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_file_entry_fprint_by_identifier(
	          NULL,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entry_fprint_by_path
	 */
	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/link.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/subdir/nested.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/zfile.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/missing.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          NULL,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_system_hierarchy_fprint without bodyfile
	 */
	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	/* Test malloc failures in volume_fprint, file_entry_fprint_by_identifier, and hierarchy_fprint
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_identifier(
		          info_handle,
		          16,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "/hello.txt" ),
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	result = info_handle_file_system_hierarchy_fprint(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entry_calculate_md5 directly and error cases
	 */
	result = libfshfs_volume_get_file_entry_by_identifier(
	          info_handle->input_volume,
	          16,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          NULL,
	          file_entry,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          NULL,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	fshfs_test_malloc_attempts_before_fail = 0;

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	if( fshfs_test_malloc_attempts_before_fail != -1 )
	{
		fshfs_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_value_with_name_fprint(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "/" ),
		          1,
		          _SYSTEM_STRING( "hello.txt" ),
		          9,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Test file_entry_value_with_name_fprint and hierarchy_fprint_file_entry error cases
	 */
	result = info_handle_file_entry_value_with_name_fprint(
	          NULL,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "hello.txt" ),
	          (size_t) SSIZE_MAX,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          NULL,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	/* Test symbolic link target allocation failure in file_entry_value_with_name_fprint
	 */
	result = libfshfs_volume_get_file_entry_by_identifier(
	          info_handle->input_volume,
	          18,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_value_with_name_fprint(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "/" ),
		          1,
		          _SYSTEM_STRING( "link.txt" ),
		          8,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Test set_bodyfile and bodyfile output mode (with MD5 enabled and disabled)
	 */
	result = info_handle_set_bodyfile(
	          NULL,
	          bodyfile_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          bodyfile_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Setting bodyfile a second time must fail
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          bodyfile_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
			break;
		}
		if( result == -1 )
		{
			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Also exercise bodyfile without MD5
	 */
	info_handle->calculate_md5 = 0;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test bodyfile name/path printing errors
	 */
	result = libfshfs_volume_get_file_entry_by_identifier(
	          info_handle->input_volume,
	          16,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          (size_t) SSIZE_MAX,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "hello.txt" ),
	          (size_t) SSIZE_MAX,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test close_input
	 */
	result = info_handle_close_input(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Free info_handle (also closes bodyfile_stream and frees input_volume)
	 */
#if defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS )
	fshfs_test_fclose_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
	          &error );

	if( fshfs_test_fclose_attempts_before_fail != -1 )
	{
		fshfs_test_fclose_attempts_before_fail = -1;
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
#else
	result = info_handle_free(
	          &info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS ) */

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 bodyfile_name );
	_wremove(
	 notify_name );
	_wremove(
	 image_name );
#else
	remove(
	 bodyfile_name );
	remove(
	 notify_name );
	remove(
	 image_name );
#endif

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( unopened_handle != NULL )
	{
		info_handle_free(
		 &unopened_handle,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 bodyfile_name );
	_wremove(
	 notify_name );
	_wremove(
	 image_name );
#else
	remove(
	 bodyfile_name );
	remove(
	 notify_name );
	remove(
	 image_name );
#endif
	return( 0 );
}

/* The operations used to test failing functions
 */
enum FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATIONS
{
	FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_PATH,
	FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_IDENTIFIER,
	FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_SYSTEM_HIERARCHY,
	FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_VOLUME,
	FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_CLOSE_INPUT,
	FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FREE
};

typedef struct fshfs_test_tools_info_handle_operation_values fshfs_test_tools_info_handle_operation_values_t;

struct fshfs_test_tools_info_handle_operation_values
{
	/* The operation
	 */
	int operation;

	/* The path, used by file entry by path
	 */
	const system_character_t *path;

	/* Value to indicate a bodyfile with MD5 hashes should be written
	 */
	int use_bodyfile;

	/* A string that the output must contain
	 */
	const char *expected_string;
};

/* Determines if a file contains a string
 * Returns 1 if found, 0 if not or -1 on error
 */
static int fshfs_test_tools_info_handle_file_contains_string(
            const char *filename,
            const char *string )
{
	char line[ 512 ];

	FILE *stream = NULL;
	int result   = 0;

	stream = file_stream_open(
	          filename,
	          "r" );

	if( stream == NULL )
	{
		return( -1 );
	}
	while( fgets(
	        line,
	        512,
	        stream ) != NULL )
	{
		if( strstr(
		     line,
		     string ) != NULL )
		{
			result = 1;

			break;
		}
	}
	if( file_stream_close(
	     stream ) != 0 )
	{
		return( -1 );
	}
	return( result );
}

/* Runs a single info handle operation
 * Returns the result of the operation
 */
static int fshfs_test_tools_info_handle_run_operation(
            info_handle_t **info_handle,
            const fshfs_test_tools_info_handle_operation_values_t *operation_values,
            libcerror_error_t **error )
{
	int result = -2;

	switch( operation_values->operation )
	{
		case FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_PATH:
			result = info_handle_file_entry_fprint_by_path(
			          *info_handle,
			          operation_values->path,
			          error );
			break;

		case FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_IDENTIFIER:
			result = info_handle_file_entry_fprint_by_identifier(
			          *info_handle,
			          16,
			          error );
			break;

		case FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_SYSTEM_HIERARCHY:
			result = info_handle_file_system_hierarchy_fprint(
			          *info_handle,
			          error );
			break;

		case FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_VOLUME:
			result = info_handle_volume_fprint(
			          *info_handle,
			          error );
			break;

		case FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_CLOSE_INPUT:
			result = info_handle_close_input(
			          *info_handle,
			          error );
			break;

		case FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FREE:
			result = info_handle_free(
			          info_handle,
			          error );
			break;

		default:
			break;
	}
	return( result );
}

/* Tests info handle functions while functions they depend on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_info_handle_failing_functions(
     void )
{
	fshfs_test_tools_info_handle_operation_values_t operation_values[ 12 ] = {
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_PATH, _SYSTEM_STRING( "/hello.txt" ), 0, "user.inline" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_PATH, _SYSTEM_STRING( "/hello.txt" ), 1, "|/hello.txt" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_PATH, _SYSTEM_STRING( "/link.txt" ), 0, "/hello.txt" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_PATH, _SYSTEM_STRING( "/link.txt" ), 1, "/link.txt -> /hello.txt" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_PATH, _SYSTEM_STRING( "/zfile.txt" ), 1, "|/zfile.txt" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_IDENTIFIER, NULL, 0, "hello.txt" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_SYSTEM_HIERARCHY, NULL, 0, "/subdir/nested.txt" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_SYSTEM_HIERARCHY, NULL, 1, "|/subdir/nested.txt" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_VOLUME, NULL, 0, "TestVol" },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_CLOSE_INPUT, NULL, 0, NULL },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FREE, NULL, 0, NULL },
		{ FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FREE, NULL, 1, NULL }
	};
	char backtrace[ 2048 ];

	int *fault_counters[ 11 ];

	const system_character_t *bodyfile_name = _SYSTEM_STRING( "fshfs_test_tools_info_failing.bodyfile" );
	const system_character_t *image_name    = _SYSTEM_STRING( "fshfs_test_tools_info_failing.hfs" );
	info_handle_t *info_handle              = NULL;
	libcerror_error_t *error                = NULL;
	FILE *notify_stream                     = NULL;
	int attempt                             = 0;
	int fault_index                         = 0;
	int fault_was_used                      = 0;
	int number_of_faults                    = 0;
	int operation_index                     = 0;
	int result                              = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	fault_counters[ number_of_faults++ ] = &fshfs_test_malloc_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &fshfs_test_memcpy_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &fshfs_test_memset_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &fshfs_test_realloc_attempts_before_fail;
#endif
#if defined( HAVE_FSHFS_TEST_RWLOCK )
	fault_counters[ number_of_faults++ ] = &fshfs_test_pthread_rwlock_init_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &fshfs_test_pthread_rwlock_destroy_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &fshfs_test_pthread_rwlock_rdlock_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &fshfs_test_pthread_rwlock_wrlock_attempts_before_fail;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	fault_counters[ number_of_faults++ ] = &fshfs_test_pthread_rwlock_unlock_attempts_before_fail;
#endif
#endif
#if defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS )
	fault_counters[ number_of_faults++ ] = &fshfs_test_fclose_attempts_before_fail;
#endif
	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          image_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( operation_index = 0;
	     operation_index < 12;
	     operation_index++ )
	{
		/* Fault index -1 runs the operation without a failing function
		 */
		for( fault_index = -1;
		     fault_index < number_of_faults;
		     fault_index++ )
		{
#if defined( HAVE_FSHFS_TEST_MEMORY )
			/* The library used to calculate the MD5 hash does not expect
			 * that memcpy can fail
			 */
			if( ( operation_values[ operation_index ].use_bodyfile != 0 )
			 && ( fault_index >= 0 )
			 && ( fault_counters[ fault_index ] == &fshfs_test_memcpy_attempts_before_fail ) )
			{
				continue;
			}
#endif
			attempt = 0;

			do
			{
				notify_stream = file_stream_open(
				                 "fshfs_test_tools_info_failing.log",
				                 "w" );

				FSHFS_TEST_ASSERT_IS_NOT_NULL(
				 "notify_stream",
				 notify_stream );

				/* Prevent the C library from allocating memory while printing
				 */
				setvbuf(
				 notify_stream,
				 NULL,
				 _IONBF,
				 0 );

				result = info_handle_initialize(
				          &info_handle,
				          (uint8_t) operation_values[ operation_index ].use_bodyfile,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				info_handle->notify_stream = notify_stream;

				if( operation_values[ operation_index ].use_bodyfile != 0 )
				{
					result = info_handle_set_bodyfile(
					          info_handle,
					          bodyfile_name,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					setvbuf(
					 info_handle->bodyfile_stream,
					 NULL,
					 _IONBF,
					 0 );
				}
				result = info_handle_open_input(
				          info_handle,
				          image_name,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				fault_was_used = 0;

				if( fault_index >= 0 )
				{
					*( fault_counters[ fault_index ] ) = attempt;
				}
				result = fshfs_test_tools_info_handle_run_operation(
				          &info_handle,
				          &( operation_values[ operation_index ] ),
				          &error );

				if( fault_index >= 0 )
				{
					fault_was_used = ( *( fault_counters[ fault_index ] ) == -1 );

					*( fault_counters[ fault_index ] ) = -1;
				}
				backtrace[ 0 ] = 0;

				if( error != NULL )
				{
					libcerror_error_backtrace_sprint(
					 error,
					 backtrace,
					 2048 );
				}
				if( ( fault_was_used != 0 )
				 && ( result != -1 )
				 && ( strstr(
				       backtrace,
				       "unable to retrieve com.apple.decmpfs attribute record" ) != NULL ) )
				{
					/* A failure to look up the compression attribute is currently
					 * not returned to the caller, hence the result is not checked
					 */
					libcerror_error_free(
					 &error );
				}
				else if( ( fault_was_used != 0 )
				      && ( result == 1 )
				      && ( error == NULL )
				      && ( operation_values[ operation_index ].use_bodyfile != 0 ) )
				{
					/* The library used to calculate the MD5 hash can recover from
					 * a failing memory allocation
					 */
				}
				else if( ( fault_was_used != 0 )
				      && ( result == 0 )
				      && ( operation_values[ operation_index ].operation == FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FILE_ENTRY_BY_IDENTIFIER ) )
				{
					/* A file entry that cannot be retrieved by identifier is reported
					 * in the output and the error is freed
					 */
					FSHFS_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				else if( fault_was_used != 0 )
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
				else
				{
					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 ( operation_values[ operation_index ].operation == FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_CLOSE_INPUT ) ? 0 : 1 );

					FSHFS_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				/* Free has already freed the info handle and close input
				 * cannot be repeated
				 */
				if( ( operation_values[ operation_index ].operation != FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_CLOSE_INPUT )
				 && ( operation_values[ operation_index ].operation != FSHFS_TEST_TOOLS_INFO_HANDLE_OPERATION_FREE ) )
				{
					result = info_handle_close_input(
					          info_handle,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				result = info_handle_free(
				          &info_handle,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = file_stream_close(
				          notify_stream );

				notify_stream = NULL;

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				if( ( fault_index == -1 )
				 && ( operation_values[ operation_index ].expected_string != NULL ) )
				{
					result = fshfs_test_tools_info_handle_file_contains_string(
					          ( operation_values[ operation_index ].use_bodyfile != 0 ) ? "fshfs_test_tools_info_failing.bodyfile" : "fshfs_test_tools_info_failing.log",
					          operation_values[ operation_index ].expected_string );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				attempt++;
			}
			while( fault_was_used != 0 );
		}
	}
	remove(
	 "fshfs_test_tools_info_failing.bodyfile" );

	remove(
	 "fshfs_test_tools_info_failing.log" );

	remove(
	 "fshfs_test_tools_info_failing.hfs" );

	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "operation: %d fault: %d attempt: %d\n",
	 operation_index,
	 fault_index,
	 attempt );

	if( error != NULL )
	{
		FSHFS_TEST_FPRINT_ERROR( error )

		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "fshfs_test_tools_info_failing.bodyfile" );

	remove(
	 "fshfs_test_tools_info_failing.log" );

	remove(
	 "fshfs_test_tools_info_failing.hfs" );

	return( 0 );
}

/* Tests the info handle output of file entries with other file types
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_info_handle_special_file_types(
     void )
{
	/* The file types and the expected string in the output
	 */
	const uint16_t file_modes[ 4 ]       = { 0x11ff, 0x21ff, 0x61ff, 0xc1ff };
	const char *expected_strings[ 4 ]    = { "prwxrwxrwx", "crwxrwxrwx", "brwxrwxrwx", "srwxrwxrwx" };
	const system_character_t *image_name = _SYSTEM_STRING( "fshfs_test_tools_info_types.hfs" );
	info_handle_t *info_handle           = NULL;
	libcerror_error_t *error             = NULL;
	FILE *notify_stream                  = NULL;
	uint8_t *file_record_data            = NULL;
	uint8_t *image                       = NULL;
	size_t image_offset                  = 0;
	int result                           = 0;
	int test_number                      = 0;

	image = (uint8_t *) memory_allocate(
	                     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fshfs_test_data_build_synthetic_hfsplus(
	          image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	image_offset = fshfs_test_data_get_catalog_record_data_offset(
	                image,
	                FSHFS_TEST_DATA_HELLO_TXT_RECORD_INDEX );

	file_record_data = &( image[ image_offset ] );

	/* Device number with a major number of 8 and a minor number of 1
	 */
	file_record_data[ 44 ] = 0x08;
	file_record_data[ 47 ] = 0x01;

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		file_record_data[ 42 ] = (uint8_t) ( file_modes[ test_number ] >> 8 );
		file_record_data[ 43 ] = (uint8_t) ( file_modes[ test_number ] & 0xff );

		result = fshfs_test_data_write_file(
		          image_name,
		          image,
		          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		notify_stream = file_stream_open(
		                 "fshfs_test_tools_info_types.log",
		                 "w" );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "notify_stream",
		 notify_stream );

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		info_handle->notify_stream = notify_stream;

		result = info_handle_open_input(
		          info_handle,
		          image_name,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "/hello.txt" ),
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_free(
		          &info_handle,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = file_stream_close(
		          notify_stream );

		notify_stream = NULL;

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = fshfs_test_tools_info_handle_file_contains_string(
		          "fshfs_test_tools_info_types.log",
		          expected_strings[ test_number ] );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Only character and block devices have a device number
		 */
		result = fshfs_test_tools_info_handle_file_contains_string(
		          "fshfs_test_tools_info_types.log",
		          "Device number" );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 ( ( test_number == 1 ) || ( test_number == 2 ) ) ? 1 : 0 );
	}
	memory_free(
	 image );

	remove(
	 "fshfs_test_tools_info_types.hfs" );

	remove(
	 "fshfs_test_tools_info_types.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	remove(
	 "fshfs_test_tools_info_types.hfs" );

	remove(
	 "fshfs_test_tools_info_types.log" );

	return( 0 );
}

/* Tests the info_handle functions with values that cause them to fail and with a hard link
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_info_handle_invalid_values_and_hard_link(
     void )
{
	const system_character_t *image_name = _SYSTEM_STRING( "fshfs_test_tools_info_link.hfs" );
	info_handle_t *info_handle           = NULL;
	libcerror_error_t *error             = NULL;
	libfshfs_volume_t *input_volume      = NULL;
	FILE *notify_stream                  = NULL;
	uint8_t *file_record_data            = NULL;
	uint8_t *image                       = NULL;
	size_t image_offset                  = 0;
	int result                           = 0;
	void *memcpy_result                  = NULL;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int attempt                          = 0;
	int fault_was_used                   = 0;
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	image = (uint8_t *) memory_allocate(
	                     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fshfs_test_data_build_synthetic_hfsplus(
	          image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Turn hello.txt into a hard link to the file with identifier 20, which is nested.txt
	 */
	image_offset = fshfs_test_data_get_catalog_record_data_offset(
	                image,
	                FSHFS_TEST_DATA_HELLO_TXT_RECORD_INDEX );

	file_record_data = &( image[ image_offset ] );

	/* A hard link has the flag 0x0020, the type "hlnk" and the creator "hfs+"
	 */
	file_record_data[ 3 ] |= 0x20;
	file_record_data[ 47 ] = 20;

	memcpy_result = memory_copy(
	                 &( file_record_data[ 48 ] ),
	                 "hlnkhfs+",
	                 8 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = fshfs_test_data_write_file(
	          image_name,
	          image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "fshfs_test_tools_info_link.log",
	                 "w" );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test a negative volume offset
	 */
	info_handle->volume_offset = -1;

	result = info_handle_open_input(
	          info_handle,
	          image_name,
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

	info_handle->volume_offset = 0;

	/* Test signaling abort without a volume
	 */
	input_volume              = info_handle->input_volume;
	info_handle->input_volume = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->input_volume = input_volume;
	input_volume              = NULL;

	/* Test printing a file entry without a path
	 */
	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          NULL,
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

	/* Test the output of a hard link
	 */
	result = info_handle_open_input(
	          info_handle,
	          image_name,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fshfs_test_tools_info_handle_file_contains_string(
	          "fshfs_test_tools_info_link.log",
	          "Link identifier\t\t: 16" );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSHFS_TEST_MEMORY )

	/* Test initializing while memory allocation fails
	 */
	do
	{
		fshfs_test_malloc_attempts_before_fail = attempt;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		fault_was_used = ( fshfs_test_malloc_attempts_before_fail == -1 );

		fshfs_test_malloc_attempts_before_fail = -1;

		if( fault_was_used != 0 )
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSHFS_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		attempt++;
	}
	while( fault_was_used != 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	memory_free(
	 image );

	remove(
	 "fshfs_test_tools_info_link.hfs" );

	remove(
	 "fshfs_test_tools_info_link.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( input_volume != NULL )
	{
		info_handle->input_volume = input_volume;
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	remove(
	 "fshfs_test_tools_info_link.hfs" );

	remove(
	 "fshfs_test_tools_info_link.log" );

	return( 0 );
}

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
	 "info_handle_system_string_copy_from_64_bit_in_decimal",
	 fshfs_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal );

	FSHFS_TEST_RUN(
	 "info_handle_initialize",
	 fshfs_test_tools_info_handle_initialize );

	FSHFS_TEST_RUN(
	 "info_handle_free",
	 fshfs_test_tools_info_handle_free );

	FSHFS_TEST_RUN(
	 "info_handle_operations",
	 fshfs_test_tools_info_handle_operations );

	FSHFS_TEST_RUN(
	 "info_handle_failing_functions",
	 fshfs_test_tools_info_handle_failing_functions );

	FSHFS_TEST_RUN(
	 "info_handle_special_file_types",
	 fshfs_test_tools_info_handle_special_file_types );

	FSHFS_TEST_RUN(
	 "info_handle_invalid_values_and_hard_link",
	 fshfs_test_tools_info_handle_invalid_values_and_hard_link );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
