/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_function_hooks.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/fshfstools_output.h"

/* Tests the fshfstools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = fshfstools_output_initialize(
	          _IONBF,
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
	result = fshfstools_output_initialize(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the fshfstools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_output.log" );
	FILE *file_stream                  = NULL;
	size_t read_count                  = 0;
	int result                         = 0;

	/* Test error cases
	 */
	fshfstools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fshfstools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_READ );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSHFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 filename );
#else
	remove(
	 filename );
#endif

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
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

/* Tests the fshfstools_output_version_fprint and fshfstools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_output.log" );
	FILE *file_stream                  = NULL;
	size_t read_count                  = 0;
	int compare_result                 = 0;
	int result                         = 0;

	/* Test error cases
	 */
	fshfstools_output_version_fprint(
	 NULL,
	 "fshfstest" );

	fshfstools_output_version_fprint(
	 stdout,
	 NULL );

	fshfstools_output_version_detailed_fprint(
	 NULL,
	 "fshfstest" );

	fshfstools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fshfstools_output_version_fprint(
	 file_stream,
	 "fshfstest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_READ );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSHFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "fshfstest",
	                  9 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fshfstools_output_version_detailed_fprint(
	 file_stream,
	 "fshfstest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_READ );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSHFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "fshfstest",
	                  9 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 filename );
#else
	remove(
	 filename );
#endif

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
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

#if defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS )

/* Tests the fshfstools_output_initialize function with setvbuf failing for stdout and stderr
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_output_initialize_failing_setvbuf(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fshfs_test_setvbuf_attempts_before_fail = test_number;

		result = fshfstools_output_initialize(
		          _IONBF,
		          &error );

		fshfs_test_setvbuf_attempts_before_fail = -1;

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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS ) */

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
	 "fshfstools_output_initialize",
	 fshfs_test_tools_output_initialize );

	FSHFS_TEST_RUN(
	 "fshfstools_output_copyright_fprint",
	 fshfs_test_tools_output_copyright_fprint );

	FSHFS_TEST_RUN(
	 "fshfstools_output_version_fprint",
	 fshfs_test_tools_output_version_fprint );

#if defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS )

	FSHFS_TEST_RUN(
	 "fshfstools_output_initialize_failing_setvbuf",
	 fshfs_test_tools_output_initialize_failing_setvbuf );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
