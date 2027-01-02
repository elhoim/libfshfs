/*
 * Tools mount_file_system type test program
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
#include "fshfs_test_functions.h"
#include "fshfs_test_libbfio.h"
#include "fshfs_test_function_hooks.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/mount_file_system.h"

#if !defined( LIBFSHFS_HAVE_BFIO )

extern \
int libfshfs_volume_open_file_io_handle(
     libfshfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfshfs_error_t **error );

#endif /* !defined( LIBFSHFS_HAVE_BFIO ) */

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_file_system_initialize(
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

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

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

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_file_system_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = mount_file_system_free(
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

/* Tests mount_file_system volume and path operations
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_file_system_operations(
     void )
{
	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libfshfs_file_entry_t *fshfs_file_entry = NULL;
	libfshfs_volume_t *fshfs_volume         = NULL;
	libfshfs_volume_t *retrieved_volume     = NULL;
	mount_file_system_t *file_system        = NULL;
	system_character_t *filename            = NULL;
	uint8_t *image                          = NULL;
	size_t filename_size                    = 0;
	uint64_t mounted_timestamp              = 0;
	int compare_result                      = 0;
	int result                              = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int test_number                         = 0;
#endif

#if defined( WINAPI ) || defined( __MINGW32__ )
	const system_character_t *hello_path    = _SYSTEM_STRING( "\\hello.txt" );
	const system_character_t *missing_path  = _SYSTEM_STRING( "\\nonexistent.txt" );
#else
	const system_character_t *hello_path    = _SYSTEM_STRING( "/hello.txt" );
	const system_character_t *missing_path  = _SYSTEM_STRING( "/nonexistent.txt" );
#endif

	/* Build synthetic HFS+ volume in memory
	 */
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

	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_initialize(
	          &fshfs_volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          fshfs_volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_file_system_signal_abort
	 */
	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_signal_abort(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test mount_file_system_set_volume and get_volume
	 */
	result = mount_file_system_set_volume(
	          file_system,
	          fshfs_volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_volume(
	          NULL,
	          fshfs_volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_volume(
	          file_system,
	          &retrieved_volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_volume",
	 retrieved_volume );

	result = mount_file_system_get_volume(
	          NULL,
	          &retrieved_volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_volume(
	          file_system,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test mount_file_system_get_mounted_timestamp
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "mounted_timestamp",
	 mounted_timestamp,
	 (uint64_t) 0 );

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test mount_file_system_get_file_entry_by_path
	 */
	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          hello_path,
	          10,
	          &fshfs_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "fshfs_file_entry",
	 fshfs_file_entry );

	/* Test mount_file_system_get_filename_from_file_entry
	 */
	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          fshfs_file_entry,
	          &filename,
	          &filename_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "filename",
	 filename );

	compare_result = system_string_compare(
	                  filename,
	                  _SYSTEM_STRING( "hello.txt" ),
	                  9 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	memory_free(
	 filename );

	filename = NULL;

	/* Test get_filename_from_file_entry error cases
	 */
	result = mount_file_system_get_filename_from_file_entry(
	          NULL,
	          fshfs_file_entry,
	          &filename,
	          &filename_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          fshfs_file_entry,
	          NULL,
	          &filename_size,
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

		result = mount_file_system_get_filename_from_file_entry(
		          file_system,
		          fshfs_file_entry,
		          &filename,
		          &filename_size,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( filename != NULL )
			{
				memory_free(
				 filename );

				filename = NULL;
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
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	result = libfshfs_file_entry_free(
	          &fshfs_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test missing path returns 0
	 */
	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          missing_path,
	          16,
	          &fshfs_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "fshfs_file_entry",
	 fshfs_file_entry );

	/* Test get_file_entry_by_path error cases
	 */
	result = mount_file_system_get_file_entry_by_path(
	          NULL,
	          hello_path,
	          10,
	          &fshfs_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          NULL,
	          10,
	          &fshfs_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          hello_path,
	          10,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_close(
	          fshfs_volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_volume_free(
	          &fshfs_volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	if( fshfs_file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &fshfs_file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( fshfs_volume != NULL )
	{
		libfshfs_volume_free(
		 &fshfs_volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

#if defined( HAVE_CLOCK_GETTIME ) && defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS )

/* Tests the mount_file_system_initialize function with a clock that cannot be read
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_file_system_initialize_without_clock(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	fshfs_test_clock_gettime_attempts_before_fail = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	fshfs_test_clock_gettime_attempts_before_fail = -1;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) && defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS ) */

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
	 "mount_file_system_initialize",
	 fshfs_test_tools_mount_file_system_initialize );

	FSHFS_TEST_RUN(
	 "mount_file_system_free",
	 fshfs_test_tools_mount_file_system_free );

	FSHFS_TEST_RUN(
	 "mount_file_system_operations",
	 fshfs_test_tools_mount_file_system_operations );

#if defined( HAVE_CLOCK_GETTIME ) && defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS )

	FSHFS_TEST_RUN(
	 "mount_file_system_initialize_without_clock",
	 fshfs_test_tools_mount_file_system_initialize_without_clock );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
