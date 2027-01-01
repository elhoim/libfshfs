/*
 * Tools getopt functions test program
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

#include "fshfs_test_macros.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/fshfstools_getopt.h"

/* The test options used by the tests
 */
static const fshfstools_option_t fshfs_test_tools_getopt_options[] =
{
	{ 'o', "offset", "specify the volume offset in bytes" },
	{ 'h', NULL, "shows this help" },
	{ 0, "source", "the source file" },
	{ 'v', NULL, NULL }
};

/* Tests the fshfstools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = fshfstools_getopt_get_options_string(
	          fshfs_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "o:h" ),
	                  3 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = fshfstools_getopt_get_options_string(
	          fshfs_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = fshfstools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fshfstools_getopt_get_options_string(
	          fshfs_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fshfstools_getopt_get_options_string(
	          fshfs_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fshfstools_getopt_get_options_string(
	          fshfs_test_tools_getopt_options,
	          4,
	          options_string,
	          1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fshfstools_getopt_get_options_string(
	          fshfs_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fshfstools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_getopt.log" );
	FILE *file_stream                  = NULL;
	size_t iterator                    = 0;
	size_t read_count                  = 0;
	int number_of_lines                = 0;
	int result                         = 0;

	/* Test error cases
	 */
	fshfstools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fshfstools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fshfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	fshfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	fshfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	fshfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fshfstools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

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

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	FSHFS_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_lines",
	 number_of_lines,
	 1 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation and embedded newline
	 */
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fshfstools_getopt_wrapped_fprint(
	 file_stream,
	 25,
	 4,
	 "\t",
	 "First line\nSecond line with more words to wrap",
	 46 );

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

/* Tests the fshfstools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_getopt_usage_fprint(
     void )
{
	fshfstools_option_t long_options[ 8 ] = {
		{ 'a', "argument_one_very_long", "First long option description for wrapping across multiple lines" },
		{ 'b', "argument_two_very_long", "Second long option description for wrapping" },
		{ 'c', "argument_three_very_long", "Third long option description" },
		{ 'd', "argument_four_very_long", "Fourth long option description" },
		{ 'e', NULL, "Flag option e" },
		{ 'f', NULL, "Flag option f" },
		{ 'g', NULL, NULL },
		{ 0, "source", "The source file" } };
	char buffer[ 2048 ];

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_getopt.log" );
	FILE *file_stream                  = NULL;
	size_t read_count                  = 0;
	int result                         = 0;

	/* Test error cases
	 */
	fshfstools_getopt_usage_fprint(
	 NULL,
	 "fshfstest",
	 "Test description",
	 fshfs_test_tools_getopt_options,
	 4 );

	fshfstools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 fshfs_test_tools_getopt_options,
	 4 );

	fshfstools_getopt_usage_fprint(
	 stdout,
	 "fshfstest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage with description and options
	 */
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fshfstools_getopt_usage_fprint(
	 file_stream,
	 "fshfstest",
	 "Use fshfstest to test getopt usage output.",
	 fshfs_test_tools_getopt_options,
	 4 );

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

	/* Test printing usage with many long options to trigger line wrapping
	 */
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fshfstools_getopt_usage_fprint(
	 file_stream,
	 "fshfstest_with_a_long_program_name",
	 NULL,
	 long_options,
	 8 );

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

/* Tests the fshfstools_getopt_usage_fprint function with an argument name that is longer than a line
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_getopt_usage_fprint_long_name(
     void )
{
	const fshfstools_option_t options[ 2 ] = {
		{ 'v', NULL, "verbose" },
		{ 0, "a_very_long_argument_name_that_does_not_fit_on_the_usage_line_and_hence_is_wrapped_0123456789", "the source" } };
	char line[ 512 ];

	FILE *stream = NULL;
	int found    = 0;
	int result   = 0;

	stream = file_stream_open(
	          "fshfs_test_tools_getopt_long_name.log",
	          "w" );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	fshfstools_getopt_usage_fprint(
	 stream,
	 "fshfstest",
	 "Description.",
	 options,
	 2 );

	result = file_stream_close(
	          stream );

	stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	stream = file_stream_open(
	          "fshfs_test_tools_getopt_long_name.log",
	          "r" );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* The argument name is printed on a new, indented, line
	 */
	while( fgets(
	        line,
	        512,
	        stream ) != NULL )
	{
		if( ( line[ 0 ] == ' ' )
		 && ( strstr(
		       line,
		       " a_very_long_argument_name" ) != NULL ) )
		{
			found = 1;
		}
	}
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "found",
	 found,
	 1 );

	result = file_stream_close(
	          stream );

	stream = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fshfs_test_tools_getopt_long_name.log" );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "fshfs_test_tools_getopt_long_name.log" );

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
	 "fshfstools_getopt_get_options_string",
	 fshfs_test_tools_getopt_get_options_string );

	FSHFS_TEST_RUN(
	 "fshfstools_getopt_wrapped_fprint",
	 fshfs_test_tools_getopt_wrapped_fprint );

	FSHFS_TEST_RUN(
	 "fshfstools_getopt_usage_fprint",
	 fshfs_test_tools_getopt_usage_fprint );

	FSHFS_TEST_RUN(
	 "fshfstools_getopt_usage_fprint_long_name",
	 fshfs_test_tools_getopt_usage_fprint_long_name );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
