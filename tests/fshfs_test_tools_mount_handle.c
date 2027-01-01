/*
 * Tools mount_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_data.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_rwlock.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/mount_file_entry.h"
#include "../fshfstools/mount_handle.h"

/* Tests mount_handle_system_string_copy_from_64_bit_in_decimal
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a4" ),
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

/* Tests mount_handle_initialize and mount_handle_free
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int test_number              = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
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

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	fshfs_test_memset_attempts_before_fail = 0;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	if( fshfs_test_memset_attempts_before_fail != -1 )
	{
		fshfs_test_memset_attempts_before_fail = -1;

		if( mount_handle != NULL )
		{
			mount_handle_free(
			 &mount_handle,
			 NULL );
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_handle setters, open, close, and get_file_entry_by_path
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_handle_operations(
     void )
{
	const system_character_t *filename     = _SYSTEM_STRING( "fshfs_test_tools_mount_handle.hfs" );
	libcerror_error_t *error               = NULL;
	mount_file_entry_t *file_entry         = NULL;
	mount_handle_t *mount_handle           = NULL;
	int result                             = 0;

#if defined( WINAPI ) || defined( __MINGW32__ )
	const system_character_t *hello_path   = _SYSTEM_STRING( "\\hello.txt" );
	const system_character_t *missing_path = _SYSTEM_STRING( "\\does_not_exist" );
	const system_character_t *nested_path  = _SYSTEM_STRING( "\\subdir\\nested.txt" );
	const system_character_t *root_path    = _SYSTEM_STRING( "\\" );
	const system_character_t *subdir_path  = _SYSTEM_STRING( "\\subdir\\" );
#else
	const system_character_t *hello_path   = _SYSTEM_STRING( "/hello.txt" );
	const system_character_t *missing_path = _SYSTEM_STRING( "/does_not_exist" );
	const system_character_t *nested_path  = _SYSTEM_STRING( "/subdir/nested.txt" );
	const system_character_t *root_path    = _SYSTEM_STRING( "/" );
	const system_character_t *subdir_path  = _SYSTEM_STRING( "/subdir/" );
#endif

	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_file_system_index
	 */
	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_file_system_index(
	          NULL,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "bad" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "101" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_offset
	 */
	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "bad" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_password and set_recovery_password
	 */
	result = mount_handle_set_password(
	          mount_handle,
	          _SYSTEM_STRING( "secret" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "secret" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_password(
	          mount_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_recovery_password(
	          mount_handle,
	          _SYSTEM_STRING( "recovery" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_recovery_password(
	          NULL,
	          _SYSTEM_STRING( "recovery" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_recovery_password(
	          mount_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "nonexistent_fshfs_mount_file.hfs" ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open regular case
	 */
	result = mount_handle_open(
	          mount_handle,
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_file_entry_by_path: root, regular file, trailing slash, missing, errors
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          root_path,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          subdir_path,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          nested_path,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          missing_path,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          root_path,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          hello_path,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test close error and regular cases
	 */
	result = mount_handle_close(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 filename );
#else
	remove(
	 filename );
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
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 filename );
#else
	remove(
	 filename );
#endif
	return( 0 );
}

/* Tests mount_handle functions while functions they depend on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_handle_failing_functions(
     void )
{
	int *fault_counters[ 10 ];

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_mount_handle_failing.hfs" );
	libcerror_error_t *error           = NULL;
	mount_file_entry_t *file_entry     = NULL;
	mount_handle_t *mount_handle       = NULL;
	int attempt                        = 0;
	int expected_result                = 0;
	int fault_index                    = 0;
	int fault_was_used                 = 0;
	int number_of_faults               = 0;
	int operation                      = 0;
	int result                         = 0;

#if defined( WINAPI ) || defined( __MINGW32__ )
	const system_character_t *path     = _SYSTEM_STRING( "\\subdir\\nested.txt" );
#else
	const system_character_t *path     = _SYSTEM_STRING( "/subdir/nested.txt" );
#endif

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
	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Operation 0 opens, 1 retrieves a file entry and 2 closes the mount handle
	 */
	for( operation = 0;
	     operation < 3;
	     operation++ )
	{
		expected_result = ( operation == 2 ) ? 0 : 1;

		for( fault_index = 0;
		     fault_index < number_of_faults;
		     fault_index++ )
		{
			attempt = 0;

			do
			{
				result = mount_handle_initialize(
				          &mount_handle,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( operation != 0 )
				{
					result = mount_handle_open(
					          mount_handle,
					          filename,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				*( fault_counters[ fault_index ] ) = attempt;

				if( operation == 0 )
				{
					result = mount_handle_open(
					          mount_handle,
					          filename,
					          &error );
				}
				else if( operation == 1 )
				{
					result = mount_handle_get_file_entry_by_path(
					          mount_handle,
					          path,
					          &file_entry,
					          &error );
				}
				else
				{
					result = mount_handle_close(
					          mount_handle,
					          &error );
				}
				fault_was_used = ( *( fault_counters[ fault_index ] ) == -1 );

				*( fault_counters[ fault_index ] ) = -1;

				if( fault_was_used != 0 )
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
					 expected_result );
				}
				if( file_entry != NULL )
				{
					result = mount_file_entry_free(
					          &file_entry,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( ( operation == 1 )
				 || ( ( operation == 0 )
				  &&  ( fault_was_used == 0 ) ) )
				{
					result = mount_handle_close(
					          mount_handle,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				result = mount_handle_free(
				          &mount_handle,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				attempt++;
			}
			while( fault_was_used != 0 );
		}
	}
	remove(
	 "fshfs_test_tools_mount_handle_failing.hfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );

		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "fshfs_test_tools_mount_handle_failing.hfs" );

	return( 0 );
}

/* Tests that a whiteout file type is presented as a regular file
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_handle_whiteout_file_type(
     void )
{
	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_mount_handle_whiteout.hfs" );
	libcerror_error_t *error           = NULL;
	mount_file_entry_t *file_entry     = NULL;
	mount_handle_t *mount_handle       = NULL;
	uint8_t *image                     = NULL;
	size_t image_offset                = 0;
	uint16_t file_mode                 = 0;
	int result                         = 0;

#if defined( WINAPI ) || defined( __MINGW32__ )
	const system_character_t *path     = _SYSTEM_STRING( "\\hello.txt" );
#else
	const system_character_t *path     = _SYSTEM_STRING( "/hello.txt" );
#endif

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

	/* Set the file mode of hello.txt
	 */
	image_offset = fshfs_test_data_get_catalog_record_data_offset(
	                image,
	                FSHFS_TEST_DATA_HELLO_TXT_RECORD_INDEX );

	image[ image_offset + 42 ] = 0xe1;
	image[ image_offset + 43 ] = 0xa4;

	result = fshfs_test_data_write_file(
	          filename,
	          image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) 0x81a4 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	remove(
	 "fshfs_test_tools_mount_handle_whiteout.hfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	remove(
	 "fshfs_test_tools_mount_handle_whiteout.hfs" );

	return( 0 );
}

/* Tests mount_handle functions with values that cause them to fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_handle_invalid_values(
     void )
{
	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_mount_handle_invalid.hfs" );
	libcerror_error_t *error           = NULL;
	mount_file_entry_t *file_entry     = NULL;
	mount_file_system_t *file_system   = NULL;
	mount_handle_t *mount_handle       = NULL;
	int result                         = 0;

	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test closing a mount handle that has not been opened
	 */
	result = mount_handle_close(
	          mount_handle,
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

	/* Test a negative volume offset
	 */
	mount_handle->volume_offset = -1;

	result = mount_handle_open(
	          mount_handle,
	          filename,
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

	mount_handle->volume_offset = 0;

	/* Test an empty path
	 */
	result = mount_handle_open(
	          mount_handle,
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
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
	 "file_entry",
	 file_entry );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test a mount handle without a file system
	 */
	file_system = mount_handle->file_system;

	mount_handle->file_system = NULL;

	result = mount_handle_signal_abort(
	          mount_handle,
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

	result = mount_handle_close(
	          mount_handle,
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

	mount_handle->file_system = file_system;
	file_system               = NULL;

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "fshfs_test_tools_mount_handle_invalid.hfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		mount_handle->file_system = file_system;
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "fshfs_test_tools_mount_handle_invalid.hfs" );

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
	 "mount_handle_system_string_copy_from_64_bit_in_decimal",
	 fshfs_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal );

	FSHFS_TEST_RUN(
	 "mount_handle_initialize",
	 fshfs_test_tools_mount_handle_initialize );

	FSHFS_TEST_RUN(
	 "mount_handle_operations",
	 fshfs_test_tools_mount_handle_operations );

	FSHFS_TEST_RUN(
	 "mount_handle_failing_functions",
	 fshfs_test_tools_mount_handle_failing_functions );

	FSHFS_TEST_RUN(
	 "mount_handle_whiteout_file_type",
	 fshfs_test_tools_mount_handle_whiteout_file_type );

	FSHFS_TEST_RUN(
	 "mount_handle_invalid_values",
	 fshfs_test_tools_mount_handle_invalid_values );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
