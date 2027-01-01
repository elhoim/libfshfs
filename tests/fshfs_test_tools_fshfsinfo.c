/*
 * Tools fshfsinfo program test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#include "fshfs_test_data.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/fshfstools_getopt.h"
#include "../fshfstools/fshfstools_libcerror.h"
#include "../fshfstools/fshfstools_libclocale.h"
#include "../fshfstools/fshfstools_libcnotify.h"
#include "../fshfstools/fshfstools_libfshfs.h"
#include "../fshfstools/fshfstools_output.h"
#include "../fshfstools/fshfstools_signal.h"
#include "../fshfstools/info_handle.h"

#if !defined( WINAPI ) && !defined( __CYGWIN__ ) && defined( HAVE_GETOPT ) && defined( HAVE_SIGNAL_H )
#define FSHFS_TEST_TOOLS_FSHFSINFO	1
#endif

#if defined( FSHFS_TEST_TOOLS_FSHFSINFO )

/* The functions that can be made to fail
 */
enum FSHFS_TEST_FAILING_FUNCTIONS
{
	FSHFS_TEST_FAILING_NONE,
	FSHFS_TEST_FAILING_LIBCLOCALE_INITIALIZE,
	FSHFS_TEST_FAILING_FSHFSTOOLS_OUTPUT_INITIALIZE,
	FSHFS_TEST_FAILING_FSHFSTOOLS_GETOPT_GET_OPTIONS_STRING,
	FSHFS_TEST_FAILING_INFO_HANDLE_INITIALIZE,
	FSHFS_TEST_FAILING_INFO_HANDLE_SIGNAL_ABORT,
	FSHFS_TEST_FAILING_INFO_HANDLE_CLOSE_INPUT,
	FSHFS_TEST_FAILING_INFO_HANDLE_FREE,
	FSHFS_TEST_FAILING_INFO_HANDLE_VOLUME_FPRINT,
	FSHFS_TEST_FAILING_INFO_HANDLE_FILE_ENTRIES_FPRINT,
	FSHFS_TEST_FAILING_INFO_HANDLE_FILE_SYSTEM_HIERARCHY_FPRINT,
	FSHFS_TEST_FAILING_CLOSE
};

static int fshfs_test_failing_function = FSHFS_TEST_FAILING_NONE;

/* Calls libclocale_initialize or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_libclocale_initialize(
            const char *program_name,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_LIBCLOCALE_INITIALIZE )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_libclocale_initialize: failing." );

		return( -1 );
	}
	return( libclocale_initialize(
	        program_name,
	        error ) );
}

/* Calls fshfstools_output_initialize or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_fshfstools_output_initialize(
            int stdio_mode,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_FSHFSTOOLS_OUTPUT_INITIALIZE )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_fshfstools_output_initialize: failing." );

		return( -1 );
	}
	return( fshfstools_output_initialize(
	        stdio_mode,
	        error ) );
}

/* Calls fshfstools_getopt_get_options_string or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_fshfstools_getopt_get_options_string(
            const fshfstools_option_t *options,
            int number_of_options,
            system_character_t *options_string,
            size_t options_string_size )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_FSHFSTOOLS_GETOPT_GET_OPTIONS_STRING )
	{
		return( -1 );
	}
	return( fshfstools_getopt_get_options_string(
	        options,
	        number_of_options,
	        options_string,
	        options_string_size ) );
}

/* Calls info_handle_initialize or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_info_handle_initialize(
            info_handle_t **info_handle,
            uint8_t calculate_md5,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_INFO_HANDLE_INITIALIZE )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_info_handle_initialize: failing." );

		return( -1 );
	}
	return( info_handle_initialize(
	        info_handle,
	        calculate_md5,
	        error ) );
}

/* Calls info_handle_signal_abort or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_info_handle_signal_abort(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_INFO_HANDLE_SIGNAL_ABORT )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_info_handle_signal_abort: failing." );

		return( -1 );
	}
	return( info_handle_signal_abort(
	        info_handle,
	        error ) );
}

/* Calls info_handle_close_input or fails
 * Returns 0 if successful or -1 on error
 */
static int fshfs_test_info_handle_close_input(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_INFO_HANDLE_CLOSE_INPUT )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_info_handle_close_input: failing." );

		return( -1 );
	}
	return( info_handle_close_input(
	        info_handle,
	        error ) );
}

/* Calls info_handle_free or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_info_handle_free(
            info_handle_t **info_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_INFO_HANDLE_FREE )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_info_handle_free: failing." );

		info_handle_free(
		 info_handle,
		 NULL );

		return( -1 );
	}
	return( info_handle_free(
	        info_handle,
	        error ) );
}

/* Calls info_handle_volume_fprint or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_info_handle_volume_fprint(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_INFO_HANDLE_VOLUME_FPRINT )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_info_handle_volume_fprint: failing." );

		return( -1 );
	}
	return( info_handle_volume_fprint(
	        info_handle,
	        error ) );
}

/* Calls info_handle_file_entries_fprint or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_info_handle_file_entries_fprint(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_INFO_HANDLE_FILE_ENTRIES_FPRINT )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_info_handle_file_entries_fprint: failing." );

		return( -1 );
	}
	return( info_handle_file_entries_fprint(
	        info_handle,
	        error ) );
}

/* Calls info_handle_file_system_hierarchy_fprint or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_info_handle_file_system_hierarchy_fprint(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_INFO_HANDLE_FILE_SYSTEM_HIERARCHY_FPRINT )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_info_handle_file_system_hierarchy_fprint: failing." );

		return( -1 );
	}
	return( info_handle_file_system_hierarchy_fprint(
	        info_handle,
	        error ) );
}

/* Calls close or fails
 * Returns 0 if successful or -1 on error
 */
static int fshfs_test_close(
            int file_descriptor )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_CLOSE )
	{
		return( -1 );
	}
	return( close(
	        file_descriptor ) );
}

/* The program prints to stdout and stderr, which the test suite expects to be empty,
 * hence redirect them to a temporary file while running functions of the program
 */
static FILE *fshfs_test_output_stream = NULL;
static int fshfs_test_saved_stdout    = -1;
static int fshfs_test_saved_stderr    = -1;

/* Restores stdout and stderr
 */
static void fshfs_test_restore_output(
             void )
{
	fflush(
	 stdout );
	fflush(
	 stderr );

	dup2(
	 fshfs_test_saved_stdout,
	 1 );
	dup2(
	 fshfs_test_saved_stderr,
	 2 );

	(close)(
	 fshfs_test_saved_stdout );
	(close)(
	 fshfs_test_saved_stderr );

	file_stream_close(
	 fshfs_test_output_stream );
}

/* Redirects stdout and stderr
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_redirect_output(
            void )
{
	fflush(
	 stdout );

	fshfs_test_output_stream = tmpfile();

	if( fshfs_test_output_stream == NULL )
	{
		return( -1 );
	}
	fshfs_test_saved_stdout = dup(
	                           1 );
	fshfs_test_saved_stderr = dup(
	                           2 );

	if( ( fshfs_test_saved_stdout == -1 )
	 || ( fshfs_test_saved_stderr == -1 )
	 || ( dup2(
	       fileno(
	        fshfs_test_output_stream ),
	       1 ) == -1 )
	 || ( dup2(
	       fileno(
	        fshfs_test_output_stream ),
	       2 ) == -1 ) )
	{
		fshfs_test_restore_output();

		return( -1 );
	}
	return( 1 );
}

/* The program is included with its main function renamed and with the functions
 * it calls redirected, so that their failures can be tested
 */
#define libclocale_initialize( program_name, error ) \
	fshfs_test_libclocale_initialize( program_name, error )

#define fshfstools_output_initialize( stdio_mode, error ) \
	fshfs_test_fshfstools_output_initialize( stdio_mode, error )

#define fshfstools_getopt_get_options_string( options, number_of_options, options_string, options_string_size ) \
	fshfs_test_fshfstools_getopt_get_options_string( options, number_of_options, options_string, options_string_size )

#define info_handle_initialize( info_handle, calculate_md5, error ) \
	fshfs_test_info_handle_initialize( info_handle, calculate_md5, error )

#define info_handle_signal_abort( info_handle, error ) \
	fshfs_test_info_handle_signal_abort( info_handle, error )

#define info_handle_close_input( info_handle, error ) \
	fshfs_test_info_handle_close_input( info_handle, error )

#define info_handle_free( info_handle, error ) \
	fshfs_test_info_handle_free( info_handle, error )

#define info_handle_volume_fprint( info_handle, error ) \
	fshfs_test_info_handle_volume_fprint( info_handle, error )

#define info_handle_file_entries_fprint( info_handle, error ) \
	fshfs_test_info_handle_file_entries_fprint( info_handle, error )

#define info_handle_file_system_hierarchy_fprint( info_handle, error ) \
	fshfs_test_info_handle_file_system_hierarchy_fprint( info_handle, error )

#define close( file_descriptor ) \
	fshfs_test_close( file_descriptor )

#define main fshfsinfo_main

#include "../fshfstools/fshfsinfo.c"

#undef main

/* Determines if a file contains a string
 * Returns 1 if found, 0 if not or -1 on error
 */
static int fshfs_test_file_contains_string(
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

/* Tests the main function of fshfsinfo
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_fshfsinfo_main(
     void )
{
	struct
	{
		int failing_function;
		int expected_exit_code;
		int number_of_arguments;
		const char *arguments[ 7 ];
		const char *expected_string;

	} test_values[ 27 ] = {
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 1, { "-h" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 1, { "-V" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 1, { "-Z" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 0, { NULL }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 4, { "-o", "0", "-v", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 3, { "-o", "bad", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 3, { "-o", "512", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 6, { "-B", "fshfs_test_tools_fshfsinfo.bodyfile", "-d", "-F", "/hello.txt", "fshfs_test_tools_fshfsinfo.hfs" }, "|/hello.txt|" },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 4, { "-B", "fshfs_test_tools_fshfsinfo.bodyfile", "-H", "fshfs_test_tools_fshfsinfo.hfs" }, "|/subdir/nested.txt|" },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 5, { "-B", "fshfs_test_tools_fshfsinfo.bodyfile", "-E", "16", "fshfs_test_tools_fshfsinfo.hfs" }, "|hello.txt|" },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 3, { "-E", "all", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 3, { "-E", "bad", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 3, { "-E", "4294967296", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 3, { "-E", "999", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 3, { "-F", "/bogus", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 3, { "-B", "nonexistent_directory/bodyfile", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 1, { "nonexistent.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_LIBCLOCALE_INITIALIZE, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_FSHFSTOOLS_OUTPUT_INITIALIZE, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_FSHFSTOOLS_GETOPT_GET_OPTIONS_STRING, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_INFO_HANDLE_INITIALIZE, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_INFO_HANDLE_CLOSE_INPUT, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_INFO_HANDLE_FREE, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_INFO_HANDLE_VOLUME_FPRINT, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_INFO_HANDLE_FILE_ENTRIES_FPRINT, EXIT_FAILURE, 3, { "-E", "all", "fshfs_test_tools_fshfsinfo.hfs" }, NULL },
		{ FSHFS_TEST_FAILING_INFO_HANDLE_FILE_SYSTEM_HIERARCHY_FPRINT, EXIT_FAILURE, 2, { "-H", "fshfs_test_tools_fshfsinfo.hfs" }, NULL }
	};
	char *argv[ 9 ];

	libcerror_error_t *error = NULL;
	int argument_index       = 0;
	int result               = 0;
	int test_number          = 0;

	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          "fshfs_test_tools_fshfsinfo.hfs",
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 27;
	     test_number++ )
	{
		argv[ 0 ] = "fshfsinfo";

		for( argument_index = 0;
		     argument_index < test_values[ test_number ].number_of_arguments;
		     argument_index++ )
		{
			argv[ argument_index + 1 ] = (char *) test_values[ test_number ].arguments[ argument_index ];
		}
		argv[ argument_index + 1 ] = NULL;

		/* Restart the parsing of the options
		 */
#if defined( __GLIBC__ )
		optind = 0;
#else
		optind = 1;
#if defined( __APPLE__ ) || defined( __DragonFly__ ) || defined( __FreeBSD__ ) || defined( __NetBSD__ ) || defined( __OpenBSD__ )
		optreset = 1;
#endif
#endif
		fshfs_test_failing_function = test_values[ test_number ].failing_function;

		result = fshfs_test_redirect_output();

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fshfsinfo_main(
		          test_values[ test_number ].number_of_arguments + 1,
		          argv );

		fshfs_test_restore_output();

		fshfs_test_failing_function = FSHFS_TEST_FAILING_NONE;

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "exit_code",
		 result,
		 test_values[ test_number ].expected_exit_code );

		if( test_values[ test_number ].expected_string != NULL )
		{
			result = fshfs_test_file_contains_string(
			          "fshfs_test_tools_fshfsinfo.bodyfile",
			          test_values[ test_number ].expected_string );

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			remove(
			 "fshfs_test_tools_fshfsinfo.bodyfile" );
		}
		FSHFS_TEST_ASSERT_IS_NULL(
		 "fshfsinfo_info_handle",
		 fshfsinfo_info_handle );
	}
	remove(
	 "fshfs_test_tools_fshfsinfo.hfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	else
	{
		fprintf(
		 stdout,
		 "test number: %d\n",
		 test_number );
	}
	remove(
	 "fshfs_test_tools_fshfsinfo.bodyfile" );

	remove(
	 "fshfs_test_tools_fshfsinfo.hfs" );

	return( 0 );
}

/* Tests the signal handler of fshfsinfo
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_fshfsinfo_signal_handler(
     void )
{
	int failing_functions[ 3 ] = {
		FSHFS_TEST_FAILING_NONE,
		FSHFS_TEST_FAILING_INFO_HANDLE_SIGNAL_ABORT,
		FSHFS_TEST_FAILING_CLOSE };

	libcerror_error_t *error = NULL;
	int result               = 0;
	int saved_stdin          = -1;
	int test_number          = 0;

	result = info_handle_initialize(
	          &fshfsinfo_info_handle,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		/* The signal handler closes stdin, keep a copy to restore it
		 */
		saved_stdin = dup(
		               0 );

		fshfs_test_failing_function = failing_functions[ test_number ];
		fshfsinfo_abort             = 0;

		result = fshfs_test_redirect_output();

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fshfsinfo_signal_handler(
		 SIGINT );

		fshfs_test_restore_output();

		fshfs_test_failing_function = FSHFS_TEST_FAILING_NONE;

		if( saved_stdin != -1 )
		{
			result = dup2(
			          saved_stdin,
			          0 );

			(close)(
			 saved_stdin );

			saved_stdin = -1;

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "fshfsinfo_abort",
		 fshfsinfo_abort,
		 1 );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "info_handle->abort",
		 fshfsinfo_info_handle->abort,
		 ( failing_functions[ test_number ] == FSHFS_TEST_FAILING_INFO_HANDLE_SIGNAL_ABORT ) ? 0 : 1 );

		fshfsinfo_info_handle->abort = 0;
	}
	result = info_handle_free(
	          &fshfsinfo_info_handle,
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
	fshfs_test_failing_function = FSHFS_TEST_FAILING_NONE;

	if( saved_stdin != -1 )
	{
		(close)(
		 saved_stdin );
	}
	if( fshfsinfo_info_handle != NULL )
	{
		info_handle_free(
		 &fshfsinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( FSHFS_TEST_TOOLS_FSHFSINFO ) */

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

#if defined( FSHFS_TEST_TOOLS_FSHFSINFO )

	FSHFS_TEST_RUN(
	 "fshfsinfo_main",
	 fshfs_test_tools_fshfsinfo_main );

	FSHFS_TEST_RUN(
	 "fshfsinfo_signal_handler",
	 fshfs_test_tools_fshfsinfo_signal_handler );

#endif /* defined( FSHFS_TEST_TOOLS_FSHFSINFO ) */

	return( EXIT_SUCCESS );

#if defined( FSHFS_TEST_TOOLS_FSHFSINFO )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( FSHFS_TEST_TOOLS_FSHFSINFO ) */
}
