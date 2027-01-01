/*
 * Library volume type test program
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
#include <byte_stream.h>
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
#include "fshfs_test_getopt.h"
#include "fshfs_test_libbfio.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_rwlock.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_volume.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fshfs_test_volume generate verbose output
#define FSHFS_TEST_VOLUME_VERBOSE
 */

#if !defined( LIBFSHFS_HAVE_BFIO )

LIBFSHFS_EXTERN \
int libfshfs_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSHFS_EXTERN \
int libfshfs_volume_open_file_io_handle(
     libfshfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfshfs_error_t **error );

#endif /* !defined( LIBFSHFS_HAVE_BFIO ) */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int fshfs_test_volume_open_source(
     libfshfs_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fshfs_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libfshfs_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libfshfs_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libfshfs_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int fshfs_test_volume_close_source(
     libfshfs_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "fshfs_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libfshfs_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libfshfs_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfshfs_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfshfs_volume_t *volume       = NULL;
	int result                      = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_initialize(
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

	volume = (libfshfs_volume_t *) 0x12345678UL;

	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	volume = NULL;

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
		/* Test libfshfs_volume_initialize with malloc failing
		 */
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_volume_initialize(
		          &volume,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfshfs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
		/* Test libfshfs_volume_initialize with memset failing
		 */
		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_volume_initialize(
		          &volume,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfshfs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_volume_free(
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

/* Tests the libfshfs_volume_open function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfshfs_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fshfs_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfshfs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_open(
	          NULL,
	          narrow_source,
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open(
	          volume,
	          NULL,
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open(
	          volume,
	          narrow_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libfshfs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSHFS_OPEN_READ,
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

	/* Clean up
	 */
	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfshfs_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfshfs_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fshfs_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfshfs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open_wide(
	          volume,
	          wide_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libfshfs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSHFS_OPEN_READ,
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

	/* Clean up
	 */
	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfshfs_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfshfs_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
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

	/* Clean up
	 */
	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_volume_close function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_volume_close(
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

/* Tests the libfshfs_volume_open and libfshfs_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libfshfs_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfshfs_volume_open_wide(
	          volume,
	          source,
	          LIBFSHFS_OPEN_READ,
	          &error );
#else
	result = libfshfs_volume_open(
	          volume,
	          source,
	          LIBFSHFS_OPEN_READ,
	          &error );
#endif

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_close(
	          volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfshfs_volume_open_wide(
	          volume,
	          source,
	          LIBFSHFS_OPEN_READ,
	          &error );
#else
	result = libfshfs_volume_open(
	          volume,
	          source,
	          LIBFSHFS_OPEN_READ,
	          &error );
#endif

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_close(
	          volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_signal_abort(
     libfshfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfshfs_volume_signal_abort(
	          volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_signal_abort(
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

/* Tests the libfshfs_volume_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_utf8_name_size(
     libfshfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfshfs_volume_get_utf8_name_size(
	          volume,
	          &utf8_string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libfshfs_volume_get_utf8_name_size(
	          volume,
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

/* Tests the libfshfs_volume_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_utf8_name(
     libfshfs_volume_t *volume )
{
	uint8_t utf8_string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfshfs_volume_get_utf8_name(
	          volume,
	          utf8_string,
	          512,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_utf8_name(
	          NULL,
	          utf8_string,
	          512,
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

	result = libfshfs_volume_get_utf8_name(
	          volume,
	          NULL,
	          512,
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

	result = libfshfs_volume_get_utf8_name(
	          volume,
	          utf8_string,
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

	result = libfshfs_volume_get_utf8_name(
	          volume,
	          utf8_string,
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfshfs_volume_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_utf16_name_size(
     libfshfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfshfs_volume_get_utf16_name_size(
	          volume,
	          &utf16_string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libfshfs_volume_get_utf16_name_size(
	          volume,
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

/* Tests the libfshfs_volume_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_utf16_name(
     libfshfs_volume_t *volume )
{
	uint16_t utf16_string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfshfs_volume_get_utf16_name(
	          volume,
	          utf16_string,
	          512,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_utf16_name(
	          NULL,
	          utf16_string,
	          512,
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

	result = libfshfs_volume_get_utf16_name(
	          volume,
	          NULL,
	          512,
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

	result = libfshfs_volume_get_utf16_name(
	          volume,
	          utf16_string,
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

	result = libfshfs_volume_get_utf16_name(
	          volume,
	          utf16_string,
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfshfs_volume_get_root_directory function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_root_directory(
     libfshfs_volume_t *volume )
{
	libcerror_error_t *error              = NULL;
	libfshfs_file_entry_t *root_directory = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libfshfs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "root_directory",
	 root_directory );

	result = libfshfs_file_entry_free(
	          &root_directory,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_root_directory(
	          NULL,
	          &root_directory,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_root_directory(
	          volume,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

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
	if( root_directory != NULL )
	{
		libfshfs_file_entry_free(
		 &root_directory,
		 NULL );
	}
	return( 0 );
}

/* Helper to write a big-endian 16-bit value into a buffer
 */
static void fshfs_test_volume_write_uint16_be(
             uint8_t *buffer,
             uint16_t value )
{
	buffer[ 0 ] = (uint8_t) ( ( value >> 8 ) & 0xff );
	buffer[ 1 ] = (uint8_t) ( value & 0xff );
}

/* Helper to write a big-endian 32-bit value into a buffer
 */
static void fshfs_test_volume_write_uint32_be(
             uint8_t *buffer,
             uint32_t value )
{
	buffer[ 0 ] = (uint8_t) ( ( value >> 24 ) & 0xff );
	buffer[ 1 ] = (uint8_t) ( ( value >> 16 ) & 0xff );
	buffer[ 2 ] = (uint8_t) ( ( value >> 8 ) & 0xff );
	buffer[ 3 ] = (uint8_t) ( value & 0xff );
}

/* Helper to write a big-endian 64-bit value into a buffer
 */
static void fshfs_test_volume_write_uint64_be(
             uint8_t *buffer,
             uint64_t value )
{
	fshfs_test_volume_write_uint32_be(
	 buffer,
	 (uint32_t) ( value >> 32 ) );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 4 ] ),
	 (uint32_t) ( value & 0xffffffffUL ) );
}

/* Helper to write a little-endian 32-bit value into a buffer
 */
static void fshfs_test_volume_write_uint32_le(
             uint8_t *buffer,
             uint32_t value )
{
	buffer[ 0 ] = (uint8_t) ( value & 0xff );
	buffer[ 1 ] = (uint8_t) ( ( value >> 8 ) & 0xff );
	buffer[ 2 ] = (uint8_t) ( ( value >> 16 ) & 0xff );
	buffer[ 3 ] = (uint8_t) ( ( value >> 24 ) & 0xff );
}

/* Helper to write a fork descriptor with a single extent
 */
static void fshfs_test_volume_write_fork(
             uint8_t *fork_data,
             uint64_t logical_size,
             uint32_t total_blocks,
             uint32_t start_block,
             uint32_t block_count )
{
	fshfs_test_volume_write_uint64_be(
	 fork_data,
	 logical_size );
	fshfs_test_volume_write_uint32_be(
	 &( fork_data[ 8 ] ),
	 4096 );
	fshfs_test_volume_write_uint32_be(
	 &( fork_data[ 12 ] ),
	 total_blocks );
	fshfs_test_volume_write_uint32_be(
	 &( fork_data[ 16 ] ),
	 start_block );
	fshfs_test_volume_write_uint32_be(
	 &( fork_data[ 20 ] ),
	 block_count );
}

/* Helper to write an ASCII string as UTF-16BE into a buffer
 * Returns the number of bytes written
 */
static size_t fshfs_test_volume_write_utf16be(
               uint8_t *buffer,
               const char *ascii_string )
{
	size_t character_index = 0;

	while( ascii_string[ character_index ] != 0 )
	{
		buffer[ character_index * 2 ]       = 0;
		buffer[ ( character_index * 2 ) + 1 ] = (uint8_t) ascii_string[ character_index ];

		character_index++;
	}
	return( character_index * 2 );
}

/* Helper to write a B-tree header node (node 0, 4096 bytes)
 */
static void fshfs_test_volume_write_btree_header_node(
             uint8_t *node,
             uint16_t depth,
             uint32_t root_node,
             uint32_t data_records,
             uint32_t first_leaf,
             uint32_t last_leaf,
             uint16_t max_key_size,
             uint32_t total_nodes,
             uint8_t key_compare_type )
{
	/* Node descriptor (14 bytes)
	 */
	node[ 8 ] = 0x01;
	fshfs_test_volume_write_uint16_be(
	 &( node[ 10 ] ),
	 3 );

	/* Header record at offset 14 (106 bytes)
	 */
	fshfs_test_volume_write_uint16_be(
	 &( node[ 14 ] ),
	 depth );
	fshfs_test_volume_write_uint32_be(
	 &( node[ 16 ] ),
	 root_node );
	fshfs_test_volume_write_uint32_be(
	 &( node[ 20 ] ),
	 data_records );
	fshfs_test_volume_write_uint32_be(
	 &( node[ 24 ] ),
	 first_leaf );
	fshfs_test_volume_write_uint32_be(
	 &( node[ 28 ] ),
	 last_leaf );
	fshfs_test_volume_write_uint16_be(
	 &( node[ 32 ] ),
	 4096 );
	fshfs_test_volume_write_uint16_be(
	 &( node[ 34 ] ),
	 max_key_size );
	fshfs_test_volume_write_uint32_be(
	 &( node[ 36 ] ),
	 total_nodes );
	node[ 46 ] = key_compare_type;

	/* Record offsets at end of 4096-byte node
	 */
	fshfs_test_volume_write_uint16_be(
	 &( node[ 4096 - 2 ] ),
	 14 );
	fshfs_test_volume_write_uint16_be(
	 &( node[ 4096 - 4 ] ),
	 120 );
	fshfs_test_volume_write_uint16_be(
	 &( node[ 4096 - 6 ] ),
	 248 );
	fshfs_test_volume_write_uint16_be(
	 &( node[ 4096 - 8 ] ),
	 504 );
}

/* Helper to write a catalog key (2-byte size + 4-byte parent + 2-byte char count + UTF-16BE)
 * Returns total key length in bytes
 */
static size_t fshfs_test_volume_write_catalog_key(
               uint8_t *buffer,
               uint32_t parent_id,
               const char *name )
{
	size_t name_bytes = 0;
	size_t name_chars = 0;

	name_bytes = fshfs_test_volume_write_utf16be(
	              &( buffer[ 8 ] ),
	              name );
	name_chars = name_bytes / 2;

	fshfs_test_volume_write_uint16_be(
	 buffer,
	 (uint16_t) ( 6 + name_bytes ) );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 2 ] ),
	 parent_id );
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 6 ] ),
	 (uint16_t) name_chars );

	return( 8 + name_bytes );
}

/* Helper to write an HFS+ directory record (88 bytes)
 */
static void fshfs_test_volume_write_directory_record(
             uint8_t *buffer,
             uint32_t identifier,
             uint32_t valence,
             uint32_t owner_id,
             uint32_t group_id,
             uint16_t file_mode,
             uint32_t added_time )
{
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 0 ] ),
	 0x0001 );
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 2 ] ),
	 0x0082 );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 4 ] ),
	 valence );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 8 ] ),
	 identifier );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 12 ] ),
	 0xd0000001UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 16 ] ),
	 0xd0000002UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 20 ] ),
	 0xd0000003UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 24 ] ),
	 0xd0000004UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 28 ] ),
	 0xd0000005UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 32 ] ),
	 owner_id );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 36 ] ),
	 group_id );
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 42 ] ),
	 file_mode );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 44 ] ),
	 0 );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 68 ] ),
	 added_time );
}

/* Helper to write an HFS+ file record (248 bytes)
 */
static void fshfs_test_volume_write_file_record(
             uint8_t *buffer,
             uint32_t identifier,
             uint32_t owner_id,
             uint32_t group_id,
             uint16_t file_mode,
             uint32_t special_permissions,
             uint32_t added_time )
{
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 0 ] ),
	 0x0002 );
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 2 ] ),
	 0x0086 );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 8 ] ),
	 identifier );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 12 ] ),
	 0xd0000011UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 16 ] ),
	 0xd0000012UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 20 ] ),
	 0xd0000013UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 24 ] ),
	 0xd0000014UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 28 ] ),
	 0xd0000015UL );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 32 ] ),
	 owner_id );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 36 ] ),
	 group_id );
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 42 ] ),
	 file_mode );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 44 ] ),
	 special_permissions );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 68 ] ),
	 added_time );
}

/* Helper to write an HFS+ thread record
 * Returns record size in bytes
 */
static size_t fshfs_test_volume_write_thread_record(
               uint8_t *buffer,
               uint16_t record_type,
               uint32_t parent_id,
               const char *name )
{
	size_t name_bytes = 0;

	name_bytes = fshfs_test_volume_write_utf16be(
	              &( buffer[ 10 ] ),
	              name );

	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 0 ] ),
	 record_type );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 4 ] ),
	 parent_id );
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 8 ] ),
	 (uint16_t) ( name_bytes / 2 ) );

	return( 10 + name_bytes );
}

/* Helper to write an attributes B-tree key
 * Returns total key length in bytes
 */
static size_t fshfs_test_volume_write_attributes_key(
               uint8_t *buffer,
               uint32_t identifier,
               const char *name )
{
	size_t name_bytes = 0;

	name_bytes = fshfs_test_volume_write_utf16be(
	              &( buffer[ 14 ] ),
	              name );

	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 0 ] ),
	 (uint16_t) ( 12 + name_bytes ) );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 4 ] ),
	 identifier );
	fshfs_test_volume_write_uint32_be(
	 &( buffer[ 8 ] ),
	 0 );
	fshfs_test_volume_write_uint16_be(
	 &( buffer[ 12 ] ),
	 (uint16_t) ( name_bytes / 2 ) );

	return( 14 + name_bytes );
}

/* Helper to build a synthetic 15-block (61440-byte) HFS+ volume image
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_volume_build_synthetic_hfsplus(
            uint8_t *image )
{
	uint8_t *block   = NULL;
	uint8_t *header  = NULL;
	size_t key_size  = 0;
	size_t offset    = 0;
	size_t rec_size  = 0;
	uint16_t rec_idx = 0;

	if( memory_set(
	     image,
	     0,
	     15 * 4096 ) == NULL )
	{
		return( -1 );
	}

	/* Block 0: Volume header at offset 1024
	 */
	header = &( image[ 1024 ] );

	header[ 0 ] = 'H';
	header[ 1 ] = '+';
	fshfs_test_volume_write_uint16_be(
	 &( header[ 2 ] ),
	 4 );
	fshfs_test_volume_write_uint32_be(
	 &( header[ 40 ] ),
	 4096 );
	fshfs_test_volume_write_uint32_be(
	 &( header[ 44 ] ),
	 15 );
	/* Extents file: blocks 5..7 (3 nodes)
	 */
	fshfs_test_volume_write_fork(
	 &( header[ 192 ] ),
	 3 * 4096,
	 3,
	 5,
	 3 );
	/* Catalog file: blocks 1..4 (4 nodes)
	 */
	fshfs_test_volume_write_fork(
	 &( header[ 272 ] ),
	 4 * 4096,
	 4,
	 1,
	 4 );
	/* Attributes file: blocks 8..10 (3 nodes)
	 */
	fshfs_test_volume_write_fork(
	 &( header[ 352 ] ),
	 3 * 4096,
	 3,
	 8,
	 3 );

	/* Catalog B-tree node 0 (block 1): header node
	 */
	fshfs_test_volume_write_btree_header_node(
	 &( image[ 1 * 4096 ] ),
	 2,
	 1,
	 10,
	 2,
	 3,
	 516,
	 4,
	 0xcf );

	/* Catalog B-tree node 1 (block 2): index/root node with 2 children (nodes 2 and 3)
	 */
	block  = &( image[ 2 * 4096 ] );
	block[ 8 ] = 0x00;
	block[ 9 ] = 1;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 10 ] ),
	 2 );

	offset = 14;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	key_size = fshfs_test_volume_write_catalog_key(
	            &( block[ offset ] ),
	            1,
	            "TestVol" );
	offset += key_size;
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset ] ),
	 2 );
	offset += 4;

	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );
	key_size = fshfs_test_volume_write_catalog_key(
	            &( block[ offset ] ),
	            16,
	            "" );
	offset += key_size;
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset ] ),
	 3 );
	offset += 4;

	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 6 ] ),
	 (uint16_t) offset );

	/* Catalog B-tree node 2 (block 3): leaf node 1 with 6 records
	 */
	block = &( image[ 3 * 4096 ] );
	fshfs_test_volume_write_uint32_be(
	 &( block[ 0 ] ),
	 3 );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 10 ] ),
	 6 );

	offset  = 14;
	rec_idx = 0;

	/* Record 0: (1, "TestVol") -> Root directory (CNID 2)
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           1,
	           "TestVol" );
	fshfs_test_volume_write_directory_record(
	 &( block[ offset ] ),
	 2,
	 4,
	 0,
	 0,
	 0x41ed,
	 0x50000001UL );
	offset += 88;
	rec_idx++;

	/* Record 1: (2, "") -> Root directory thread
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "" );
	rec_size = fshfs_test_volume_write_thread_record(
	            &( block[ offset ] ),
	            0x0003,
	            1,
	            "TestVol" );
	offset += rec_size;
	rec_idx++;

	/* Record 2: (2, "hello.txt") -> Regular file (CNID 16), 4111 bytes (block 11 + overflow block 12) + resource fork (block 14)
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "hello.txt" );
	fshfs_test_volume_write_file_record(
	 &( block[ offset ] ),
	 16,
	 501,
	 20,
	 0x81a4,
	 0,
	 0x50000002UL );
	fshfs_test_volume_write_fork(
	 &( block[ offset + 88 ] ),
	 4111,
	 2,
	 11,
	 1 );
	fshfs_test_volume_write_fork(
	 &( block[ offset + 168 ] ),
	 13,
	 1,
	 14,
	 1 );
	offset += 248;
	rec_idx++;

	/* Record 3: (2, "link.txt") -> Symbolic link (CNID 17), target in block 13
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "link.txt" );
	fshfs_test_volume_write_file_record(
	 &( block[ offset ] ),
	 17,
	 501,
	 20,
	 0xa1ff,
	 0,
	 0x50000003UL );
	fshfs_test_volume_write_fork(
	 &( block[ offset + 88 ] ),
	 10,
	 1,
	 13,
	 1 );
	offset += 248;
	rec_idx++;

	/* Record 4: (2, "subdir") -> Subdirectory (CNID 18)
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "subdir" );
	fshfs_test_volume_write_directory_record(
	 &( block[ offset ] ),
	 18,
	 1,
	 501,
	 20,
	 0x41ed,
	 0x50000004UL );
	offset += 88;
	rec_idx++;

	/* Record 5: (2, "zfile.txt") -> Compressed file (CNID 19), empty data fork, com.apple.decmpfs xattr
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "zfile.txt" );
	fshfs_test_volume_write_file_record(
	 &( block[ offset ] ),
	 19,
	 501,
	 20,
	 0x81a4,
	 0,
	 0x50000005UL );
	offset += 248;
	rec_idx++;

	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );

	/* Catalog B-tree node 3 (block 4): leaf node 2 with 4 records
	 */
	block = &( image[ 4 * 4096 ] );
	fshfs_test_volume_write_uint32_be(
	 &( block[ 4 ] ),
	 2 );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 10 ] ),
	 4 );

	offset  = 14;
	rec_idx = 0;

	/* Record 0: (16, "") -> File thread for hello.txt
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           16,
	           "" );
	offset += fshfs_test_volume_write_thread_record(
	           &( block[ offset ] ),
	           0x0004,
	           2,
	           "hello.txt" );
	rec_idx++;

	/* Record 1: (18, "") -> Directory thread for subdir
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           18,
	           "" );
	offset += fshfs_test_volume_write_thread_record(
	           &( block[ offset ] ),
	           0x0003,
	           2,
	           "subdir" );
	rec_idx++;

	/* Record 2: (18, "nested.txt") -> Regular file (CNID 20), character device mode for device_number? Use regular file
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           18,
	           "nested.txt" );
	fshfs_test_volume_write_file_record(
	 &( block[ offset ] ),
	 20,
	 501,
	 20,
	 0x81a4,
	 0,
	 0x50000006UL );
	fshfs_test_volume_write_fork(
	 &( block[ offset + 88 ] ),
	 13,
	 1,
	 14,
	 1 );
	offset += 248;
	rec_idx++;

	/* Record 3: (20, "") -> File thread for nested.txt
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_catalog_key(
	           &( block[ offset ] ),
	           20,
	           "" );
	offset += fshfs_test_volume_write_thread_record(
	           &( block[ offset ] ),
	           0x0004,
	           18,
	           "nested.txt" );
	rec_idx++;

	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );

	/* Extents overflow B-tree node 0 (block 5): header node
	 */
	fshfs_test_volume_write_btree_header_node(
	 &( image[ 5 * 4096 ] ),
	 2,
	 1,
	 1,
	 2,
	 2,
	 10,
	 3,
	 0 );

	/* Extents overflow B-tree node 1 (block 6): index/root node -> leaf node 2
	 */
	block      = &( image[ 6 * 4096 ] );
	block[ 8 ] = 0x00;
	block[ 9 ] = 1;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 10 ] ),
	 1 );

	offset = 14;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	fshfs_test_volume_write_uint16_be(
	 &( block[ offset ] ),
	 10 );
	block[ offset + 2 ] = 0;
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 4 ] ),
	 16 );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 8 ] ),
	 1 );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 2 );
	offset += 16;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );

	/* Extents overflow B-tree node 2 (block 7): leaf node with overflow extent for CNID 16 data fork
	 */
	block      = &( image[ 7 * 4096 ] );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 10 ] ),
	 1 );

	offset = 14;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	fshfs_test_volume_write_uint16_be(
	 &( block[ offset ] ),
	 10 );
	block[ offset + 2 ] = 0;
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 4 ] ),
	 16 );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 8 ] ),
	 1 );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 12 );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 16 ] ),
	 1 );
	offset += 12 + 64;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );

	/* Attributes B-tree node 0 (block 8): header node
	 */
	fshfs_test_volume_write_btree_header_node(
	 &( image[ 8 * 4096 ] ),
	 2,
	 1,
	 3,
	 2,
	 2,
	 266,
	 3,
	 0 );

	/* Attributes B-tree node 1 (block 9): index/root node -> leaf node 2
	 */
	block      = &( image[ 9 * 4096 ] );
	block[ 8 ] = 0x00;
	block[ 9 ] = 1;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 10 ] ),
	 1 );

	offset = 14;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_attributes_key(
	           &( block[ offset ] ),
	           16,
	           "user.fork" );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset ] ),
	 2 );
	offset += 4;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );

	/* Attributes B-tree node 2 (block 10): leaf node with 3 attribute records
	 */
	block      = &( image[ 10 * 4096 ] );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_volume_write_uint16_be(
	 &( block[ 10 ] ),
	 3 );

	offset  = 14;
	rec_idx = 0;

	/* Attr 0: (16, "user.fork") -> fork attribute pointing to block 14
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_attributes_key(
	           &( block[ offset ] ),
	           16,
	           "user.fork" );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset ] ),
	 0x00000020UL );
	fshfs_test_volume_write_fork(
	 &( block[ offset + 8 ] ),
	 13,
	 1,
	 14,
	 1 );
	offset += 88;
	rec_idx++;

	/* Attr 1: (16, "user.inline") -> inline attribute "attr_val"
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_attributes_key(
	           &( block[ offset ] ),
	           16,
	           "user.inline" );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset ] ),
	 0x00000010UL );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 8 );
	if( memory_copy(
	     &( block[ offset + 16 ] ),
	     "attr_val",
	     8 ) == NULL )
	{
		return( -1 );
	}
	offset += 24;
	rec_idx++;

	/* Attr 2: (19, "com.apple.decmpfs") -> inline method 3 uncompressed "Compressed!"
	 */
	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_volume_write_attributes_key(
	           &( block[ offset ] ),
	           19,
	           "com.apple.decmpfs" );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset ] ),
	 0x00000010UL );
	fshfs_test_volume_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 28 );
	if( memory_copy(
	     &( block[ offset + 16 ] ),
	     "fpmc",
	     4 ) == NULL )
	{
		return( -1 );
	}
	fshfs_test_volume_write_uint32_le(
	 &( block[ offset + 20 ] ),
	 3 );
	fshfs_test_volume_write_uint32_le(
	 &( block[ offset + 24 ] ),
	 11 );
	block[ offset + 32 ] = 0xff;
	if( memory_copy(
	     &( block[ offset + 33 ] ),
	     "Compressed!",
	     11 ) == NULL )
	{
		return( -1 );
	}
	offset += 44;
	rec_idx++;

	fshfs_test_volume_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );

	/* Block 11: hello.txt first block
	 */
	if( memory_copy(
	     &( image[ 11 * 4096 ] ),
	     "Hello, HFS+ world!",
	     18 ) == NULL )
	{
		return( -1 );
	}
	/* Block 12: hello.txt overflow block
	 */
	if( memory_copy(
	     &( image[ 12 * 4096 ] ),
	     "Overflow block!",
	     15 ) == NULL )
	{
		return( -1 );
	}
	/* Block 13: link.txt symlink target
	 */
	if( memory_copy(
	     &( image[ 13 * 4096 ] ),
	     "/hello.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	/* Block 14: resource fork / user.fork / nested.txt data
	 */
	if( memory_copy(
	     &( image[ 14 * 4096 ] ),
	     "ResourceFork!",
	     13 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the libfshfs_volume_get_file_entry_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_file_entry_by_identifier(
     libfshfs_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	libfshfs_file_entry_t *file_entry = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfshfs_volume_get_file_entry_by_identifier(
	          volume,
	          2,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test non-existent identifier
	 */
	result = libfshfs_volume_get_file_entry_by_identifier(
	          volume,
	          999999UL,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_file_entry_by_identifier(
	          NULL,
	          2,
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

	result = libfshfs_volume_get_file_entry_by_identifier(
	          volume,
	          2,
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

	file_entry = (libfshfs_file_entry_t *) 0x12345678UL;

	result = libfshfs_volume_get_file_entry_by_identifier(
	          volume,
	          2,
	          &file_entry,
	          &error );

	file_entry = NULL;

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
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_volume_get_file_entry_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_file_entry_by_utf8_path(
     libfshfs_volume_t *volume )
{
	uint8_t root_path[ 2 ]            = { '/', 0 };
	uint8_t missing_path[ 16 ]        = "/does_not_exist";

	libcerror_error_t *error          = NULL;
	libfshfs_file_entry_t *file_entry = NULL;
	int result                        = 0;

	/* Test root path
	 */
	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test missing path
	 */
	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          missing_path,
	          15,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          NULL,
	          root_path,
	          1,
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

	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          NULL,
	          1,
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

	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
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
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_volume_get_file_entry_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_get_file_entry_by_utf16_path(
     libfshfs_volume_t *volume )
{
	uint16_t root_path[ 2 ]           = { '/', 0 };
	uint16_t missing_path[ 9 ]        = { '/', 'm', 'i', 's', 's', 'i', 'n', 'g', 0 };

	libcerror_error_t *error          = NULL;
	libfshfs_file_entry_t *file_entry = NULL;
	int result                        = 0;

	/* Test root path
	 */
	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test missing path
	 */
	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          missing_path,
	          8,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          NULL,
	          root_path,
	          1,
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

	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          NULL,
	          1,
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

	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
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
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests a synthetic in-memory HFS+ volume end-to-end
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_synthetic_hfsplus(
     void )
{
	uint16_t utf16_buffer[ 64 ];
	uint8_t data_buffer[ 64 ];
	uint8_t utf8_buffer[ 64 ];
	uint16_t nested_utf16_path[ 19 ]  = { '/', 's', 'u', 'b', 'd', 'i', 'r', '/', 'n', 'e', 's', 't', 'e', 'd', '.', 't', 'x', 't', 0 };
	uint16_t hello_utf16_name[ 10 ]   = { 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't', 0 };
	uint16_t xattr_utf16_name[ 12 ]   = { 'u', 's', 'e', 'r', '.', 'i', 'n', 'l', 'i', 'n', 'e', 0 };

	libbfio_handle_t *file_io_handle                    = NULL;
	libcerror_error_t *error                            = NULL;
	libfshfs_data_stream_t *resource_fork               = NULL;
	libfshfs_extended_attribute_t *extended_attribute   = NULL;
	libfshfs_file_entry_t *file_entry                   = NULL;
	libfshfs_file_entry_t *parent_file_entry            = NULL;
	libfshfs_file_entry_t *root_directory               = NULL;
	libfshfs_file_entry_t *sub_file_entry               = NULL;
	libfshfs_volume_t *volume                           = NULL;
	uint8_t *image                                      = NULL;
	off64_t extent_offset                               = 0;
	off64_t offset                                      = 0;
	size64_t extent_size                                = 0;
	size64_t size                                       = 0;
	size_t string_size                                  = 0;
	ssize_t read_count                                  = 0;
	int32_t posix_time                                  = 0;
	uint32_t extent_flags                               = 0;
	uint32_t hfs_time                                   = 0;
	uint32_t identifier                                 = 0;
	uint32_t parent_identifier                          = 0;
	uint32_t value_32bit                                = 0;
	uint16_t file_mode                                  = 0;
	int number_of_attributes                            = 0;
	int number_of_extents                               = 0;
	int number_of_sub_entries                           = 0;
	int result                                          = 0;

	image = (uint8_t *) memory_allocate(
	                     15 * 4096 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fshfs_test_volume_build_synthetic_hfsplus(
	          image );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test classic HFS MDB unsupported path
	 */
	image[ 1024 ] = 'B';
	image[ 1025 ] = 'D';

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          image,
	          15 * 4096,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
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

	/* Test invalid open arguments
	 */
	result = libfshfs_volume_open(
	          NULL,
	          "nonexistent",
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open(
	          volume,
	          "",
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open(
	          volume,
	          "nonexistent_fshfs_test_volume_file",
	          LIBFSHFS_OPEN_READ,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libfshfs_volume_open_wide(
	          NULL,
	          L"nonexistent",
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_volume_open_wide(
	          volume,
	          L"nonexistent_fshfs_test_volume_file",
	          LIBFSHFS_OPEN_READ,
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
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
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

	/* Restore HFS+ signature and open synthetic HFS+ volume
	 */
	image[ 1024 ] = 'H';
	image[ 1025 ] = '+';

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Run standard volume API tests on synthetic HFS+ volume
	 */
	result = fshfs_test_volume_signal_abort(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_utf8_name_size(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_utf8_name(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_utf16_name_size(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_utf16_name(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_root_directory(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_file_entry_by_identifier(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_file_entry_by_utf8_path(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_get_file_entry_by_utf16_path(
	          volume );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root directory and sub file entry enumberation / lookup
	 */
	result = libfshfs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "root_directory",
	 root_directory );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_get_parent_file_entry(
	          root_directory,
	          &parent_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "parent_file_entry",
	 parent_file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          root_directory,
	          &number_of_sub_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 4 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          root_directory,
	          0,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_directory,
	          (uint8_t *) "HELLO.TXT",
	          9,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_directory,
	          hello_utf16_name,
	          9,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_free(
	          &root_directory,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test hello.txt: metadata, overflow extent reading, seeking, resource fork, extended attributes
	 */
	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/hello.txt",
	          10,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_get_identifier(
	          file_entry,
	          &identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 identifier,
	 16 );

	result = libfshfs_file_entry_get_parent_identifier(
	          file_entry,
	          &parent_identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "parent_identifier",
	 parent_identifier,
	 2 );

	result = libfshfs_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "parent_file_entry",
	 parent_file_entry );

	result = libfshfs_file_entry_free(
	          &parent_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_creation_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "creation_time",
	 hfs_time,
	 (uint32_t) 0xd0000011UL );

	result = libfshfs_file_entry_get_modification_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_entry_modification_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_access_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_backup_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_added_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT32(
	 "added_time",
	 posix_time,
	 (int32_t) 0x50000002L );

	result = libfshfs_file_entry_get_file_mode(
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
	 0x81a4 );

	result = libfshfs_file_entry_get_owner_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "owner_identifier",
	 value_32bit,
	 501 );

	result = libfshfs_file_entry_get_group_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "group_identifier",
	 value_32bit,
	 20 );

	result = libfshfs_file_entry_get_utf8_name_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 10 );

	result = libfshfs_file_entry_get_utf8_name(
	          file_entry,
	          utf8_buffer,
	          64,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_utf16_name_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_utf16_name(
	          file_entry,
	          utf16_buffer,
	          64,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file entry size, read, seek, offset, extents (including overflow extent)
	 */
	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 4111 );

	read_count = libfshfs_file_entry_read_buffer(
	              file_entry,
	              data_buffer,
	              18,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 18 );

	result = memory_compare(
	          data_buffer,
	          "Hello, HFS+ world!",
	          18 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 18 );

	offset = libfshfs_file_entry_seek_offset(
	          file_entry,
	          4096,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 4096 );

	read_count = libfshfs_file_entry_read_buffer(
	              file_entry,
	              data_buffer,
	              15,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 15 );

	result = memory_compare(
	          data_buffer,
	          "Overflow block!",
	          15 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buffer,
	              15,
	              4096,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 15 );

	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 2 );

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
	          1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "extent_offset",
	 extent_offset,
	 (int64_t) ( 12 * 4096 ) );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent_size",
	 extent_size,
	 (uint64_t) 4096 );

	/* Test resource fork
	 */
	result = libfshfs_file_entry_has_resource_fork(
	          file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          &resource_fork,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "resource_fork",
	 resource_fork );

	read_count = libfshfs_data_stream_read_buffer_at_offset(
	              resource_fork,
	              data_buffer,
	              13,
	              0,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 13 );

	result = memory_compare(
	          data_buffer,
	          "ResourceFork!",
	          13 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_data_stream_free(
	          &resource_fork,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test extended attributes (inline and fork)
	 */
	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_attributes",
	 number_of_attributes,
	 2 );

	result = libfshfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "user.inline",
	          11,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          xattr_utf16_name,
	          11,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attribute",
	 extended_attribute );

	read_count = libfshfs_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              data_buffer,
	              13,
	              0,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 13 );

	result = memory_compare(
	          data_buffer,
	          "ResourceFork!",
	          13 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

	result = libfshfs_extended_attribute_get_size(
	          extended_attribute,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 13 );

	offset = libfshfs_extended_attribute_seek_offset(
	          extended_attribute,
	          0,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	result = libfshfs_extended_attribute_get_offset(
	          extended_attribute,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extended_attribute_get_utf8_name_size(
	          extended_attribute,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extended_attribute_get_utf8_name(
	          extended_attribute,
	          utf8_buffer,
	          64,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extended_attribute_get_utf16_name_size(
	          extended_attribute,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extended_attribute_get_utf16_name(
	          extended_attribute,
	          utf16_buffer,
	          64,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "user.inline",
	          11,
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attribute",
	 extended_attribute );

	read_count = libfshfs_extended_attribute_read_buffer(
	              extended_attribute,
	              data_buffer,
	              8,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	result = memory_compare(
	          data_buffer,
	          "attr_val",
	          8 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          xattr_utf16_name,
	          11,
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test symbolic link (/link.txt)
	 */
	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/link.txt",
	          9,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 11 );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buffer,
	          64,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buffer,
	          64,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test nested file via UTF-8 and UTF-16 path (exercises second catalog leaf node)
	 */
	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/subdir/nested.txt",
	          18,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_identifier(
	          file_entry,
	          &identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 identifier,
	 20 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          nested_utf16_path,
	          18,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test compressed file (/zfile.txt)
	 */
	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/zfile.txt",
	          10,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 11 );

	read_count = libfshfs_file_entry_read_buffer(
	              file_entry,
	              data_buffer,
	              11,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 11 );

	result = memory_compare(
	          data_buffer,
	          "Compressed!",
	          11 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Close and free synthetic volume
	 */
	result = libfshfs_volume_close(
	          volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Also test HFSX (version 5, leaf-root height=1 B-trees)
	 */
	image[ 1024 ] = 'H';
	image[ 1025 ] = 'X';
	fshfs_test_volume_write_uint16_be(
	 &( image[ 1026 ] ),
	 5 );
	/* Point catalog, extents, attributes root directly to their leaf node 2
	 */
	fshfs_test_volume_write_uint16_be(
	 &( image[ ( 1 * 4096 ) + 14 ] ),
	 1 );
	fshfs_test_volume_write_uint32_be(
	 &( image[ ( 1 * 4096 ) + 16 ] ),
	 2 );
	image[ ( 1 * 4096 ) + 46 ] = 0xbc;
	fshfs_test_volume_write_uint16_be(
	 &( image[ ( 5 * 4096 ) + 14 ] ),
	 1 );
	fshfs_test_volume_write_uint32_be(
	 &( image[ ( 5 * 4096 ) + 16 ] ),
	 2 );
	fshfs_test_volume_write_uint16_be(
	 &( image[ ( 8 * 4096 ) + 14 ] ),
	 1 );
	fshfs_test_volume_write_uint32_be(
	 &( image[ ( 8 * 4096 ) + 16 ] ),
	 2 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/hello.txt",
	          10,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_attributes",
	 number_of_attributes,
	 2 );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buffer,
	              15,
	              4096,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 15 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          root_directory,
	          &number_of_sub_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_directory,
	          (uint8_t *) "hello.txt",
	          9,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_directory,
	          hello_utf16_name,
	          9,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_free(
	          &root_directory,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_close(
	          volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attribute != NULL )
	{
		libfshfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( resource_fork != NULL )
	{
		libfshfs_data_stream_free(
		 &resource_fork,
		 NULL );
	}
	if( sub_file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( parent_file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &parent_file_entry,
		 NULL );
	}
	if( root_directory != NULL )
	{
		libfshfs_file_entry_free(
		 &root_directory,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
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

/* Tests volume open, open_wide, open_file_io_handle, close, and getter error paths
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_open_and_errors(
     void )
{
	uint8_t bad_image[ 4096 ];
	uint8_t hfs_mdb_image[ 4096 ];
	uint8_t utf8_name[ 32 ];
	uint16_t utf16_name[ 32 ];
	uint16_t utf16_path[ 6 ]          = { '/', 't', 'e', 's', 't', 0 };

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfshfs_file_entry_t *file_entry = NULL;
	libfshfs_volume_t *volume         = NULL;
	void *memset_result               = NULL;
	size_t string_size                = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open error cases (no specimen file needed)
	 */
	result = libfshfs_volume_open(
	          NULL,
	          "nonexistent.hfs",
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open(
	          volume,
	          NULL,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open(
	          volume,
	          "nonexistent.hfs",
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open(
	          volume,
	          "/nonexistent_libfshfs_test_volume_path.hfs",
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libfshfs_volume_open_wide(
	          NULL,
	          L"nonexistent.hfs",
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open_wide(
	          volume,
	          L"nonexistent.hfs",
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open_wide(
	          volume,
	          L"/nonexistent_libfshfs_test_volume_path.hfs",
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test open_file_io_handle error cases
	 */
	result = libfshfs_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test close on unopened volume
	 */
	result = libfshfs_volume_close(
	          volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test getters on unopened volume
	 */
	result = libfshfs_volume_get_utf8_name_size(
	          volume,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_utf16_name_size(
	          volume,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_file_entry_by_identifier(
	          volume,
	          2,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/test",
	          5,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          5,
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_file_io_handle with invalid signature image
	 */
	memset_result = memory_set(
	                 bad_image,
	                 0,
	                 4096 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          bad_image,
	          4096,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = fshfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test open_file_io_handle with classic HFS MDB ("BD" at offset 1024)
	 */
	memset_result = memory_set(
	                 hfs_mdb_image,
	                 0,
	                 4096 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	hfs_mdb_image[ 1024 ]      = 'B';
	hfs_mdb_image[ 1025 ]      = 'D';
	hfs_mdb_image[ 1024 + 20 ] = 0x00;
	hfs_mdb_image[ 1024 + 21 ] = 0x00;
	hfs_mdb_image[ 1024 + 22 ] = 0x02;
	hfs_mdb_image[ 1024 + 23 ] = 0x00;

	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          hfs_mdb_image,
	          4096,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = fshfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test open_file_io_handle with HFS+ header ("H+") but invalid catalog fork
	 */
	hfs_mdb_image[ 1024 ]      = 'H';
	hfs_mdb_image[ 1025 ]      = '+';
	hfs_mdb_image[ 1024 + 3 ]  = 4;
	hfs_mdb_image[ 1024 + 42 ] = 0x10;
	hfs_mdb_image[ 1024 + 43 ] = 0x00;
	hfs_mdb_image[ 1024 + 47 ] = 4;
	/* Catalog fork logical size = 4096, 1 block at block 99 (out of bounds)
	 */
	hfs_mdb_image[ 1024 + 272 + 6 ]  = 0x10;
	hfs_mdb_image[ 1024 + 272 + 15 ] = 1;
	hfs_mdb_image[ 1024 + 272 + 19 ] = 99;
	hfs_mdb_image[ 1024 + 272 + 23 ] = 1;

	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          hfs_mdb_image,
	          4096,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = fshfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

	result = libfshfs_internal_volume_open_read(
	          NULL,
	          file_io_handle,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_internal_volume_open_read(
	          (libfshfs_internal_volume_t *) volume,
	          NULL,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests opening and closing a synthetic HFS+ volume file on disk
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_synthetic_file_open(
     void )
{
	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_volume_synthetic.hfs" );
#if defined( HAVE_FSHFS_TEST_MEMORY )
	uint8_t utf8_path[ 11 ]            = "/hello.txt";
	uint16_t utf16_path[ 11 ]          = { '/', 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't', 0 };
#endif

	libbfio_handle_t *corrupt_bfio     = NULL;
	libcerror_error_t *error           = NULL;
	libfshfs_file_entry_t *file_entry  = NULL;
	libfshfs_volume_t *volume          = NULL;
	uint8_t *corrupt_image             = NULL;
	int result                         = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int test_number                    = 0;
#endif

	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fshfs_test_volume_open(
	          filename );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = fshfs_test_volume_open_wide(
	          filename );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif

	result = fshfs_test_volume_open_file_io_handle(
	          filename );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_volume_open_close(
	          filename );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test freeing a volume while still open, plus getter malloc failures
	 */
	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test corrupt extents B-tree and corrupt attributes B-tree in open_read
	 */
	corrupt_image = (uint8_t *) memory_allocate(
	                             FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "corrupt_image",
	 corrupt_image );

	result = fshfs_test_data_build_synthetic_hfsplus(
	          corrupt_image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Corrupt extents B-tree header node (block 5)
	 */
	corrupt_image[ ( 5 * 4096 ) + 8 ] = 0x99;

	result = fshfs_test_open_file_io_handle(
	          &corrupt_bfio,
	          corrupt_image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          corrupt_bfio,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = fshfs_test_close_file_io_handle(
	          &corrupt_bfio,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Restore extents B-tree and corrupt attributes B-tree header node (block 8)
	 */
	result = fshfs_test_data_build_synthetic_hfsplus(
	          corrupt_image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	corrupt_image[ ( 8 * 4096 ) + 8 ] = 0x99;

	result = fshfs_test_open_file_io_handle(
	          &corrupt_bfio,
	          corrupt_image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          corrupt_bfio,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = fshfs_test_close_file_io_handle(
	          &corrupt_bfio,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test invalid open_file_io_handle with bad catalog fork (zero size)
	 */
	result = fshfs_test_data_build_synthetic_hfsplus(
	          corrupt_image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	corrupt_image[ 1024 + 272 + 6 ] = 0;
	corrupt_image[ 1024 + 272 + 7 ] = 0;

	result = fshfs_test_open_file_io_handle(
	          &corrupt_bfio,
	          corrupt_image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          corrupt_bfio,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = fshfs_test_close_file_io_handle(
	          &corrupt_bfio,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 corrupt_image );

	corrupt_image = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfshfs_volume_open_wide(
	          volume,
	          filename,
	          LIBFSHFS_OPEN_READ,
	          &error );
#else
	result = libfshfs_volume_open(
	          volume,
	          filename,
	          LIBFSHFS_OPEN_READ,
	          &error );
#endif
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening an already open volume fails
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfshfs_volume_open_wide(
	          volume,
	          filename,
	          LIBFSHFS_OPEN_READ,
	          &error );
#else
	result = libfshfs_volume_open(
	          volume,
	          filename,
	          LIBFSHFS_OPEN_READ,
	          &error );
#endif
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
	     test_number < 6;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_volume_get_root_directory(
		          volume,
		          &file_entry,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfshfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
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
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          utf8_path,
		          10,
		          &file_entry,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfshfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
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
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_volume_get_file_entry_by_utf16_path(
		          volume,
		          utf16_path,
		          10,
		          &file_entry,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfshfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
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

	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	/* Test libfshfs_volume_open with malloc failures
	 */
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		result = libfshfs_volume_initialize(
		          &volume,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fshfs_test_malloc_attempts_before_fail = test_number;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libfshfs_volume_open_wide(
		          volume,
		          filename,
		          LIBFSHFS_OPEN_READ,
		          &error );
#else
		result = libfshfs_volume_open(
		          volume,
		          filename,
		          LIBFSHFS_OPEN_READ,
		          &error );
#endif
		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			libfshfs_volume_free(
			 &volume,
			 NULL );

			break;
		}
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libfshfs_volume_free(
		          &volume,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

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
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( corrupt_bfio != NULL )
	{
		libbfio_handle_free(
		 &corrupt_bfio,
		 NULL );
	}
	if( corrupt_image != NULL )
	{
		memory_free(
		 corrupt_image );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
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

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* The operations used to test failing functions
 */
enum FSHFS_TEST_VOLUME_OPERATIONS
{
	FSHFS_TEST_VOLUME_OPERATION_OPEN,
	FSHFS_TEST_VOLUME_OPERATION_CLOSE,
	FSHFS_TEST_VOLUME_OPERATION_GET_UTF8_NAME_SIZE,
	FSHFS_TEST_VOLUME_OPERATION_GET_UTF8_NAME,
	FSHFS_TEST_VOLUME_OPERATION_GET_UTF16_NAME_SIZE,
	FSHFS_TEST_VOLUME_OPERATION_GET_UTF16_NAME,
	FSHFS_TEST_VOLUME_OPERATION_GET_ROOT_DIRECTORY,
	FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_IDENTIFIER,
	FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH,
	FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH,
	FSHFS_TEST_VOLUME_OPERATION_FREE,
	FSHFS_TEST_VOLUME_OPERATION_FREE_FILE,
	FSHFS_TEST_VOLUME_OPERATION_CHECK_SIGNATURE
};

typedef struct fshfs_test_volume_operation_values fshfs_test_volume_operation_values_t;

struct fshfs_test_volume_operation_values
{
	/* The operation
	 */
	int operation;

	/* The path or NULL if not used
	 */
	const char *path;

	/* The identifier, used by get file entry by identifier
	 */
	uint32_t identifier;

	/* The expected result if no function fails
	 */
	int expected_result;

	/* The expected value if no function fails
	 */
	uint64_t expected_value;
};

/* Runs a single volume operation
 * Returns the result of the operation or -2 if an object was returned on error
 */
static int fshfs_test_volume_run_operation(
            libfshfs_volume_t *volume,
            libbfio_handle_t *file_io_handle,
            const fshfs_test_volume_operation_values_t *operation_values,
            libfshfs_file_entry_t **file_entry,
            uint64_t *value,
            libcerror_error_t **error )
{
	uint16_t utf16_path[ 32 ]   = { 0 };
	uint16_t utf16_string[ 64 ] = { 0 };
	uint8_t utf8_string[ 64 ]   = { 0 };
	size_t path_index           = 0;
	size_t path_length          = 0;
	size_t string_size          = 0;
	int result                  = 0;

	*value = 0;

	if( operation_values->path != NULL )
	{
		path_length = narrow_string_length(
		               operation_values->path );

		for( path_index = 0;
		     path_index < path_length;
		     path_index++ )
		{
			utf16_path[ path_index ] = (uint16_t) operation_values->path[ path_index ];
		}
	}
	switch( operation_values->operation )
	{
		case FSHFS_TEST_VOLUME_OPERATION_OPEN:
			result = libfshfs_volume_open_file_io_handle(
			          volume,
			          file_io_handle,
			          LIBFSHFS_OPEN_READ,
			          error );
			break;

		case FSHFS_TEST_VOLUME_OPERATION_CLOSE:
			result = libfshfs_volume_close(
			          volume,
			          error );
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_UTF8_NAME_SIZE:
			result = libfshfs_volume_get_utf8_name_size(
			          volume,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_UTF8_NAME:
			result = libfshfs_volume_get_utf8_name(
			          volume,
			          utf8_string,
			          64,
			          error );

			*value = utf8_string[ 0 ];
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_UTF16_NAME_SIZE:
			result = libfshfs_volume_get_utf16_name_size(
			          volume,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_UTF16_NAME:
			result = libfshfs_volume_get_utf16_name(
			          volume,
			          utf16_string,
			          64,
			          error );

			*value = utf16_string[ 0 ];
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_ROOT_DIRECTORY:
			result = libfshfs_volume_get_root_directory(
			          volume,
			          file_entry,
			          error );
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_IDENTIFIER:
			result = libfshfs_volume_get_file_entry_by_identifier(
			          volume,
			          operation_values->identifier,
			          file_entry,
			          error );
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH:
			result = libfshfs_volume_get_file_entry_by_utf8_path(
			          volume,
			          (uint8_t *) operation_values->path,
			          path_length,
			          file_entry,
			          error );
			break;

		case FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH:
			result = libfshfs_volume_get_file_entry_by_utf16_path(
			          volume,
			          utf16_path,
			          path_length,
			          file_entry,
			          error );
			break;

		case FSHFS_TEST_VOLUME_OPERATION_FREE:
		case FSHFS_TEST_VOLUME_OPERATION_FREE_FILE:
			result = libfshfs_volume_free(
			          &volume,
			          error );
			break;

		case FSHFS_TEST_VOLUME_OPERATION_CHECK_SIGNATURE:
			result = libfshfs_check_volume_signature(
			          "fshfs_test_volume_failing.hfs",
			          error );
			break;

		default:
			result = -2;
			break;
	}
	/* A file entry must only be returned if successful
	 */
	if( ( *file_entry != NULL )
	 && ( result != 1 ) )
	{
		result = -2;
	}
	return( result );
}

/* Tests volume functions while functions they depend on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_failing_functions(
     void )
{
	fshfs_test_volume_operation_values_t operation_values[] = {
		{ FSHFS_TEST_VOLUME_OPERATION_OPEN, NULL, 0, 1, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_CLOSE, NULL, 0, 0, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_UTF8_NAME_SIZE, NULL, 0, 1, 8 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_UTF8_NAME, NULL, 0, 1, 'T' },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_UTF16_NAME_SIZE, NULL, 0, 1, 8 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_UTF16_NAME, NULL, 0, 1, 'T' },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_ROOT_DIRECTORY, NULL, 0, 1, 2 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_IDENTIFIER, NULL, 2, 1, 2 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_IDENTIFIER, NULL, 16, 1, 16 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_IDENTIFIER, NULL, 20, 1, 20 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_IDENTIFIER, NULL, 99, 0, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, "/", 0, 1, 2 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, "/hello.txt", 0, 1, 16 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, "/subdir/nested.txt", 0, 1, 20 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, "/bogus", 0, 0, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, "/subdir/bogus", 0, 0, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, "/", 0, 1, 2 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, "/hello.txt", 0, 1, 16 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, "/subdir/nested.txt", 0, 1, 20 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, "/bogus", 0, 0, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, "/subdir/bogus", 0, 0, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_FREE, NULL, 0, 1, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_FREE_FILE, NULL, 0, 1, 0 },
		{ FSHFS_TEST_VOLUME_OPERATION_CHECK_SIGNATURE, NULL, 0, 1, 0 }
	};
	int *fault_counters[ 10 ];

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_volume_failing.hfs" );
	libbfio_handle_t *file_io_handle   = NULL;
	libcerror_error_t *error           = NULL;
	libfshfs_file_entry_t *file_entry  = NULL;
	libfshfs_volume_t *volume          = NULL;
	uint8_t *image                     = NULL;
	uint64_t value                     = 0;
	uint32_t identifier                = 0;
	int attempt                        = 0;
	int fault_index                    = 0;
	int fault_was_used                 = 0;
	int number_of_faults               = 0;
	int number_of_operations           = 0;
	int operation_index                = 0;
	int result                         = 0;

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

	number_of_operations = (int) ( sizeof( operation_values ) / sizeof( operation_values[ 0 ] ) );

	for( operation_index = 0;
	     operation_index < number_of_operations;
	     operation_index++ )
	{
		/* Fault index -1 runs the operation without a failing function
		 */
		for( fault_index = -1;
		     fault_index < number_of_faults;
		     fault_index++ )
		{
			attempt = 0;

			do
			{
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
				          &volume,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( operation_values[ operation_index ].operation == FSHFS_TEST_VOLUME_OPERATION_FREE_FILE )
				{
					result = libfshfs_volume_open(
					          volume,
					          "fshfs_test_volume_failing.hfs",
					          LIBFSHFS_OPEN_READ,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				else if( operation_values[ operation_index ].operation != FSHFS_TEST_VOLUME_OPERATION_OPEN )
				{
					result = libfshfs_volume_open_file_io_handle(
					          volume,
					          file_io_handle,
					          LIBFSHFS_OPEN_READ,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				fault_was_used = 0;

				if( fault_index >= 0 )
				{
					*( fault_counters[ fault_index ] ) = attempt;
				}
				result = fshfs_test_volume_run_operation(
				          volume,
				          file_io_handle,
				          &( operation_values[ operation_index ] ),
				          &file_entry,
				          &value,
				          &error );

				if( fault_index >= 0 )
				{
					fault_was_used = ( *( fault_counters[ fault_index ] ) == -1 );

					*( fault_counters[ fault_index ] ) = -1;
				}
#if defined( HAVE_FSHFS_TEST_RWLOCK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
				/* The lock is released after the file entry has been created
				 */
				if( ( result == -2 )
				 && ( fault_was_used != 0 )
				 && ( fault_counters[ fault_index ] == &fshfs_test_pthread_rwlock_unlock_attempts_before_fail ) )
				{
					result = -1;
				}
#endif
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
					 operation_values[ operation_index ].expected_result );

					FSHFS_TEST_ASSERT_IS_NULL(
					 "error",
					 error );

					/* The expected value of a file entry is its identifier
					 */
					if( file_entry != NULL )
					{
						result = libfshfs_file_entry_get_identifier(
						          file_entry,
						          &identifier,
						          &error );

						FSHFS_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						value = identifier;
					}
					FSHFS_TEST_ASSERT_EQUAL_UINT64(
					 "value",
					 value,
					 operation_values[ operation_index ].expected_value );
				}
				if( file_entry != NULL )
				{
					result = libfshfs_file_entry_free(
					          &file_entry,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( ( operation_values[ operation_index ].operation == FSHFS_TEST_VOLUME_OPERATION_FREE )
				 || ( operation_values[ operation_index ].operation == FSHFS_TEST_VOLUME_OPERATION_FREE_FILE ) )
				{
					/* The volume has been freed by the operation
					 */
					volume = NULL;
				}
				result = libfshfs_volume_free(
				          &volume,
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

				attempt++;
			}
			while( fault_was_used != 0 );
		}
	}
	memory_free(
	 image );

	remove(
	 "fshfs_test_volume_failing.hfs" );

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
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fshfs_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	remove(
	 "fshfs_test_volume_failing.hfs" );

	return( 0 );
}

#if defined( HAVE_FSHFS_TEST_MEMORY )

/* Tests the libfshfs_volume_open function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_open_failing_memory(
     void )
{
	int *fault_counters[ 4 ];

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_volume_open_failing.hfs" );
	libcerror_error_t *error           = NULL;
	libfshfs_volume_t *volume          = NULL;
	int attempt                        = 0;
	int fault_index                    = 0;
	int fault_was_used                 = 0;
	int result                         = 0;

	fault_counters[ 0 ] = &fshfs_test_malloc_attempts_before_fail;
	fault_counters[ 1 ] = &fshfs_test_memcpy_attempts_before_fail;
	fault_counters[ 2 ] = &fshfs_test_memset_attempts_before_fail;
	fault_counters[ 3 ] = &fshfs_test_realloc_attempts_before_fail;

	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( fault_index = 0;
	     fault_index < 4;
	     fault_index++ )
	{
		attempt = 0;

		do
		{
			result = libfshfs_volume_initialize(
			          &volume,
			          &error );

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( fault_counters[ fault_index ] ) = attempt;

			result = libfshfs_volume_open(
			          volume,
			          "fshfs_test_volume_open_failing.hfs",
			          LIBFSHFS_OPEN_READ,
			          &error );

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
				 1 );

				FSHFS_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
			result = libfshfs_volume_free(
			          &volume,
			          &error );

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			attempt++;
		}
		while( fault_was_used != 0 );
	}
	remove(
	 "fshfs_test_volume_open_failing.hfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	remove(
	 "fshfs_test_volume_open_failing.hfs" );

	return( 0 );
}

#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

/* Tests the libfshfs_volume functions with an output value that is already set and write access
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_invalid_arguments(
     void )
{
	uint16_t utf16_path[ 1 ]          = { '/' };

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfshfs_file_entry_t *file_entry = NULL;
	libfshfs_volume_t *volume         = NULL;
	uint8_t *image                    = NULL;
	int result                        = 0;

	/* Initialize test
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
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ_WRITE,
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

	/* The output value is only checked, it is never dereferenced
	 */
	file_entry = (libfshfs_file_entry_t *) 0x12345678UL;

	result = libfshfs_volume_get_root_directory(
	          volume,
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

	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/",
	          1,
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

	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          1,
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

	file_entry = NULL;

	result = libfshfs_volume_free(
	          &volume,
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
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fshfs_test_close_file_io_handle(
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

/* Tests the libfshfs_volume and libfshfs_file_entry functions with damaged B-tree nodes
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_damaged_btree_nodes(
     void )
{
	/* The damaged byte, which is at byte offset relative to the start of a record or,
	 * if record index is -1, to the start of the block. If in_child_number is set the
	 * byte offset is relative to the end of the key, hence in the sub node number.
	 * The expected results are of: nested.txt by UTF-8 and UTF-16 path, hello.txt by
	 * UTF-8 and UTF-16 path, identifiers 20 and 16, the number of sub file entries of
	 * "/" and "/subdir", and the number of extended attributes and extents of hello.txt
	 */
	struct
	{
		int block;
		int record_index;
		int in_child_number;
		int byte_offset;
		uint8_t value;
		int expected_results[ 10 ];

	} test_values[ 13 ] = {
		/* A catalog leaf name of nested.txt that is a lone surrogate
		 */
		{ 4, 2, 0, 8, 0xd8, { -1, -1, 1, 1, -1, 1, 1, 1, 1, 1 } },
		/* A catalog leaf name of hello.txt that is a lone surrogate
		 */
		{ 3, 2, 0, 8, 0xd8, { -1, -1, -1, -1, 1, -1, 1, -1, -1, -1 } },
		/* A catalog index record that refers to a node that does not exist
		 */
		{ 2, 1, 1, 3, 0x63, { -1, -1, 1, 1, -1, -1, 1, -1, 1, 1 } },
		/* A catalog leaf key size of nested.txt that is out of bounds
		 */
		{ 4, 2, 0, 0, 0xff, { -1, -1, 1, 1, -1, 1, 1, -1, 1, 1 } },
		/* A catalog leaf key size of link.txt that is out of bounds
		 */
		{ 3, 3, 0, 0, 0xff, { -1, -1, 1, 1, 1, -1, -1, -1, 1, 1 } },
		/* An attributes index record that refers to a node that does not exist
		 */
		{ 9, 0, 1, 3, 0x63, { 1, 1, 1, 1, 1, 1, 1, 1, -1, 1 } },
		/* An attributes leaf key size that is out of bounds
		 */
		{ 10, 0, 0, 0, 0xff, { 1, 1, 1, 1, 1, 1, 1, 1, -1, 1 } },
		/* An attributes index key size that is out of bounds
		 */
		{ 9, 0, 0, 0, 0xff, { 1, 1, 1, 1, 1, 1, 1, 1, -1, 1 } },
		/* An attributes leaf node with the type of a header node
		 */
		{ 10, -1, 0, 8, 0x01, { 1, 1, 1, 1, 1, 1, 1, 1, -1, 1 } },
		/* An extents index record that refers to a node that does not exist
		 */
		{ 6, 0, 1, 3, 0x63, { 1, 1, 1, 1, 1, 1, 1, 1, 1, -1 } },
		/* An extents leaf key size that is out of bounds
		 */
		{ 7, 0, 0, 0, 0xff, { 1, 1, 1, 1, 1, 1, 1, 1, 1, -1 } },
		/* An extents index key size that is out of bounds
		 */
		{ 6, 0, 0, 0, 0xff, { 1, 1, 1, 1, 1, 1, 1, 1, 1, -1 } },
		/* An extents leaf node with the type of a header node
		 */
		{ 7, -1, 0, 8, 0x01, { 1, 1, 1, 1, 1, 1, 1, 1, 1, -1 } }
	};
	const char *paths[ 10 ] = {
		"/subdir/nested.txt", "/subdir/nested.txt", "/hello.txt", "/hello.txt",
		NULL, NULL, "/", "/subdir", "/hello.txt", "/hello.txt" };

	uint16_t utf16_path[ 32 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfshfs_file_entry_t *file_entry = NULL;
	libfshfs_volume_t *volume         = NULL;
	uint8_t *image                    = NULL;
	size_t offset                     = 0;
	size_t path_index                 = 0;
	size_t path_length                = 0;
	size_t record_entry_offset        = 0;
	int number_of_values              = 0;
	int operation                     = 0;
	int result                        = 0;
	int test_number                   = 0;

	image = (uint8_t *) memory_allocate(
	                     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	for( test_number = 0;
	     test_number < 13;
	     test_number++ )
	{
		result = fshfs_test_data_build_synthetic_hfsplus(
		          image,
		          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		offset = (size_t) test_values[ test_number ].block * 4096;

		if( test_values[ test_number ].record_index >= 0 )
		{
			/* The record offsets are stored at the end of the node
			 */
			record_entry_offset = offset + 4096 - ( 2 * ( (size_t) test_values[ test_number ].record_index + 1 ) );
			offset             += ( (size_t) image[ record_entry_offset ] << 8 ) | image[ record_entry_offset + 1 ];
		}
		if( test_values[ test_number ].in_child_number != 0 )
		{
			offset += 2 + ( ( (size_t) image[ offset ] << 8 ) | image[ offset + 1 ] );
		}
		image[ offset + test_values[ test_number ].byte_offset ] = test_values[ test_number ].value;

		for( operation = 0;
		     operation < 10;
		     operation++ )
		{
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
			          &volume,
			          &error );

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libfshfs_volume_open_file_io_handle(
			          volume,
			          file_io_handle,
			          LIBFSHFS_OPEN_READ,
			          &error );

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( paths[ operation ] == NULL )
			{
				result = libfshfs_volume_get_file_entry_by_identifier(
				          volume,
				          ( operation == 4 ) ? 20 : 16,
				          &file_entry,
				          &error );
			}
			else
			{
				path_length = narrow_string_length(
				               paths[ operation ] );

				for( path_index = 0;
				     path_index < path_length;
				     path_index++ )
				{
					utf16_path[ path_index ] = (uint16_t) paths[ operation ][ path_index ];
				}
				if( ( operation == 1 )
				 || ( operation == 3 ) )
				{
					result = libfshfs_volume_get_file_entry_by_utf16_path(
					          volume,
					          utf16_path,
					          path_length,
					          &file_entry,
					          &error );
				}
				else
				{
					result = libfshfs_volume_get_file_entry_by_utf8_path(
					          volume,
					          (uint8_t *) paths[ operation ],
					          path_length,
					          &file_entry,
					          &error );
				}
			}
			if( result == 1 )
			{
				if( ( operation == 6 )
				 || ( operation == 7 ) )
				{
					result = libfshfs_file_entry_get_number_of_sub_file_entries(
					          file_entry,
					          &number_of_values,
					          &error );
				}
				else if( operation == 8 )
				{
					result = libfshfs_file_entry_get_number_of_extended_attributes(
					          file_entry,
					          &number_of_values,
					          &error );
				}
				else if( operation == 9 )
				{
					result = libfshfs_file_entry_get_number_of_extents(
					          file_entry,
					          &number_of_values,
					          &error );
				}
			}
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 test_values[ test_number ].expected_results[ operation ] );

			if( result == -1 )
			{
				FSHFS_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );
			}
			/* An error can also be set if the result is 1, since a failure to look up
			 * the compression attribute is currently not returned to the caller
			 */
			libcerror_error_free(
			 &error );

			if( file_entry != NULL )
			{
				result = libfshfs_file_entry_free(
				          &file_entry,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			result = libfshfs_volume_free(
			          &volume,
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
		}
	}
	memory_free(
	 image );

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
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fshfs_test_close_file_io_handle(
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

/* The data of the callback file IO handle
 */
static uint8_t *fshfs_test_volume_io_data      = NULL;
static size_t fshfs_test_volume_io_data_size   = 0;
static off64_t fshfs_test_volume_io_offset     = 0;
static int fshfs_test_volume_io_is_open_result = 0;
static int fshfs_test_volume_io_close_result   = 0;
static int fshfs_test_volume_io_is_open        = 0;

/* Opens the callback file IO handle
 * Returns 1 if successful
 */
static int fshfs_test_volume_io_open(
            intptr_t *io_handle FSHFS_TEST_ATTRIBUTE_UNUSED,
            int access_flags FSHFS_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( io_handle )
	FSHFS_TEST_UNREFERENCED_PARAMETER( access_flags )
	FSHFS_TEST_UNREFERENCED_PARAMETER( error )

	fshfs_test_volume_io_is_open = 1;

	return( 1 );
}

/* Closes the callback file IO handle
 * Returns the configured close result
 */
static int fshfs_test_volume_io_close(
            intptr_t *io_handle FSHFS_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( io_handle )

	fshfs_test_volume_io_is_open = 0;

	if( fshfs_test_volume_io_close_result != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "fshfs_test_volume_io_close: unable to close." );
	}
	return( fshfs_test_volume_io_close_result );
}

/* Reads from the callback file IO handle
 * Returns the number of bytes read if successful or -1 on error
 */
static ssize_t fshfs_test_volume_io_read(
                intptr_t *io_handle FSHFS_TEST_ATTRIBUTE_UNUSED,
                uint8_t *buffer,
                size_t size,
                libcerror_error_t **error FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( io_handle )
	FSHFS_TEST_UNREFERENCED_PARAMETER( error )

	if( fshfs_test_volume_io_offset >= (off64_t) fshfs_test_volume_io_data_size )
	{
		return( 0 );
	}
	if( size > (size_t) ( fshfs_test_volume_io_data_size - fshfs_test_volume_io_offset ) )
	{
		size = (size_t) ( fshfs_test_volume_io_data_size - fshfs_test_volume_io_offset );
	}
	if( memory_copy(
	     buffer,
	     &( fshfs_test_volume_io_data[ fshfs_test_volume_io_offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	fshfs_test_volume_io_offset += size;

	return( (ssize_t) size );
}

/* Seeks an offset in the callback file IO handle
 * Returns the offset
 */
static off64_t fshfs_test_volume_io_seek_offset(
                intptr_t *io_handle FSHFS_TEST_ATTRIBUTE_UNUSED,
                off64_t offset,
                int whence FSHFS_TEST_ATTRIBUTE_UNUSED,
                libcerror_error_t **error FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( io_handle )
	FSHFS_TEST_UNREFERENCED_PARAMETER( whence )
	FSHFS_TEST_UNREFERENCED_PARAMETER( error )

	fshfs_test_volume_io_offset = offset;

	return( offset );
}

/* Determines if the callback file IO handle is open
 * Returns -1 if configured to fail, otherwise 1 if open or 0 if not
 */
static int fshfs_test_volume_io_check_is_open(
            intptr_t *io_handle FSHFS_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( io_handle )

	if( fshfs_test_volume_io_is_open_result != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "fshfs_test_volume_io_check_is_open: unable to determine if open." );

		return( fshfs_test_volume_io_is_open_result );
	}
	return( fshfs_test_volume_io_is_open );
}

/* Tests the libfshfs_volume functions with a file IO handle that fails and invalid values
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_volume_failing_file_io_handle(
     void )
{
	uint8_t invalid_utf8_path[ 2 ]                   = { '/', 0xc0 };
	uint16_t invalid_utf16_path[ 2 ]                 = { '/', 0xd800 };
	int block_numbers[ 3 ]                           = { 1, 5, 8 };

	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libfshfs_directory_entry_t *root_directory_entry = NULL;
	libfshfs_file_entry_t *file_entry                = NULL;
	libfshfs_file_system_t *file_system              = NULL;
	libfshfs_internal_volume_t *internal_volume      = NULL;
	libfshfs_io_handle_t *io_handle                  = NULL;
	libfshfs_volume_header_t *volume_header          = NULL;
	libfshfs_volume_t *volume                        = NULL;
	uint8_t *image                                   = NULL;
	size_t block_offset                              = 0;
	int io_handle_value                              = 0;
	int result                                       = 0;
	int test_number                                  = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int attempt                                      = 0;
	int fault_was_used                               = 0;
	void *memset_result                              = NULL;
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	/* Initialize test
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

	fshfs_test_volume_io_data      = image;
	fshfs_test_volume_io_data_size = FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE;

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &io_handle_value,
	          NULL,
	          NULL,
	          &fshfs_test_volume_io_open,
	          &fshfs_test_volume_io_close,
	          &fshfs_test_volume_io_read,
	          NULL,
	          &fshfs_test_volume_io_seek_offset,
	          NULL,
	          &fshfs_test_volume_io_check_is_open,
	          NULL,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a file IO handle that cannot determine if it is open
	 */
	fshfs_test_volume_io_is_open_result = -1;

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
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

	result = libfshfs_check_volume_signature_file_io_handle(
	          file_io_handle,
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

	fshfs_test_volume_io_is_open_result = 0;

	/* Test a file IO handle that cannot be closed
	 */
	fshfs_test_volume_io_close_result = -1;

	result = libfshfs_check_volume_signature_file_io_handle(
	          file_io_handle,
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

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_close(
	          volume,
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

	fshfs_test_volume_io_close_result = 0;

	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfshfs_internal_volume_t *) volume;

	/* Test reading the volume again while its values are already set
	 */
	volume_header        = internal_volume->volume_header;
	file_system          = internal_volume->file_system;
	root_directory_entry = internal_volume->root_directory_entry;
	io_handle            = internal_volume->io_handle;

	result = libfshfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          1024,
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

	internal_volume->volume_header          = NULL;
	internal_volume->master_directory_block = (libfshfs_master_directory_block_t *) volume_header;

	result = libfshfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          1024,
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

	internal_volume->master_directory_block = NULL;

	result = libfshfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          1024,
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

	internal_volume->file_system = NULL;

	result = libfshfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          1024,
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

	/* Test a volume without an IO handle
	 */
	internal_volume->io_handle = NULL;

	result = libfshfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          1024,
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

	result = libfshfs_volume_signal_abort(
	          volume,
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

	internal_volume->io_handle            = io_handle;
	internal_volume->file_system          = file_system;
	internal_volume->volume_header        = volume_header;
	internal_volume->root_directory_entry = root_directory_entry;
	internal_volume                       = NULL;

	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test paths that are not valid Unicode
	 */
	result = libfshfs_volume_initialize(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSHFS_OPEN_READ,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          invalid_utf8_path,
	          2,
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

	result = libfshfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          invalid_utf16_path,
	          2,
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

	result = libfshfs_volume_free(
	          &volume,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a header node with a level that is out of bounds, of the catalog, extents
	 * and attributes B-tree files, which start at blocks 1, 5 and 8
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		block_offset = (size_t) block_numbers[ test_number ] * 4096;

		image[ block_offset + 9 ] = 9;

		result = libfshfs_volume_initialize(
		          &volume,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfshfs_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSHFS_OPEN_READ,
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

		result = libfshfs_volume_free(
		          &volume,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		image[ block_offset + 9 ] = 0;
	}
#if defined( HAVE_FSHFS_TEST_MEMORY )

	/* Test failing to allocate memory while opening a HFS volume. The master directory
	 * block only has a signature, hence open also fails if all memory is allocated
	 */
	memset_result = memory_set(
	                 image,
	                 0,
	                 FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	image[ 1024 ] = 'B';
	image[ 1025 ] = 'D';

	do
	{
		result = libfshfs_volume_initialize(
		          &volume,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fshfs_test_malloc_attempts_before_fail = attempt;

		result = libfshfs_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSHFS_OPEN_READ,
		          &error );

		fault_was_used = ( fshfs_test_malloc_attempts_before_fail == -1 );

		fshfs_test_malloc_attempts_before_fail = -1;

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libfshfs_volume_free(
		          &volume,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		attempt++;
	}
	while( fault_was_used != 0 );

#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( internal_volume != NULL )
	{
		/* Restore the values that were replaced
		 */
		internal_volume->io_handle              = io_handle;
		internal_volume->file_system            = file_system;
		internal_volume->volume_header          = volume_header;
		internal_volume->master_directory_block = NULL;
		internal_volume->root_directory_entry   = root_directory_entry;
	}
	fshfs_test_volume_io_close_result   = 0;
	fshfs_test_volume_io_is_open_result = 0;

	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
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

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfshfs_volume_t *volume         = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int result                        = 0;

	while( ( option = fshfs_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fshfs_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSHFS_TEST_VOLUME_VERBOSE )
	libfshfs_notify_set_verbose(
	 1 );
	libfshfs_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FSHFS_TEST_RUN(
	 "libfshfs_volume_initialize",
	 fshfs_test_volume_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_volume_free",
	 fshfs_test_volume_free );

	FSHFS_TEST_RUN(
	 "libfshfs_volume_close",
	 fshfs_test_volume_close );

	FSHFS_TEST_RUN(
	 "libfshfs_volume_synthetic_hfsplus",
	 fshfs_test_volume_synthetic_hfsplus );

	FSHFS_TEST_RUN(
	 "libfshfs_volume_open_and_errors",
	 fshfs_test_volume_open_and_errors );

	FSHFS_TEST_RUN(
	 "libfshfs_volume_synthetic_file_open",
	 fshfs_test_volume_synthetic_file_open );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfshfs_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSHFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_open",
		 fshfs_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_open_wide",
		 fshfs_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_open_file_io_handle",
		 fshfs_test_volume_open_file_io_handle,
		 source );

		FSHFS_TEST_RUN(
		 "libfshfs_volume_close",
		 fshfs_test_volume_close );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_open_close",
		 fshfs_test_volume_open_close,
		 source );

	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = fshfs_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_signal_abort",
		 fshfs_test_volume_signal_abort,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

		/* TODO: add tests for libfshfs_internal_volume_open_read
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_utf8_name_size",
		 fshfs_test_volume_get_utf8_name_size,
		 volume );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_utf8_name",
		 fshfs_test_volume_get_utf8_name,
		 volume );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_utf16_name_size",
		 fshfs_test_volume_get_utf16_name_size,
		 volume );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_utf16_name",
		 fshfs_test_volume_get_utf16_name,
		 volume );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_file_entry_by_identifier",
		 fshfs_test_volume_get_file_entry_by_identifier,
		 volume );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_root_directory",
		 fshfs_test_volume_get_root_directory,
		 volume );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_file_entry_by_utf8_path",
		 fshfs_test_volume_get_file_entry_by_utf8_path,
		 volume );

		FSHFS_TEST_RUN_WITH_ARGS(
		 "libfshfs_volume_get_file_entry_by_utf16_path",
		 fshfs_test_volume_get_file_entry_by_utf16_path,
		 volume );

		/* Clean up
		 */
		result = fshfs_test_volume_close_source(
		          &volume,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSHFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

	FSHFS_TEST_RUN(
	 "libfshfs_volume_failing_functions",
	 fshfs_test_volume_failing_functions );

#if defined( HAVE_FSHFS_TEST_MEMORY )

	FSHFS_TEST_RUN(
	 "libfshfs_volume_open_failing_memory",
	 fshfs_test_volume_open_failing_memory );

#endif

	FSHFS_TEST_RUN(
	 "libfshfs_volume_invalid_arguments",
	 fshfs_test_volume_invalid_arguments );

	FSHFS_TEST_RUN(
	 "libfshfs_volume_damaged_btree_nodes",
	 fshfs_test_volume_damaged_btree_nodes );

	FSHFS_TEST_RUN(
	 "libfshfs_volume_failing_file_io_handle",
	 fshfs_test_volume_failing_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfshfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

