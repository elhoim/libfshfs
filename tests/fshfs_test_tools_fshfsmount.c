/*
 * Tools fshfsmount program test program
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
#include "../fshfstools/mount_fuse.h"
#include "../fshfstools/mount_handle.h"

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) ) && !defined( __APPLE__ ) && !defined( WINAPI ) && !defined( __CYGWIN__ ) && defined( HAVE_GETOPT ) && defined( HAVE_SIGNAL_H )
#define FSHFS_TEST_TOOLS_FSHFSMOUNT	1
#endif

#if defined( FSHFS_TEST_TOOLS_FSHFSMOUNT )

/* The functions that can be made to fail
 */
enum FSHFS_TEST_FAILING_FUNCTIONS
{
	FSHFS_TEST_FAILING_NONE,
	FSHFS_TEST_FAILING_LIBCLOCALE_INITIALIZE,
	FSHFS_TEST_FAILING_FSHFSTOOLS_OUTPUT_INITIALIZE,
	FSHFS_TEST_FAILING_FSHFSTOOLS_GETOPT_GET_OPTIONS_STRING,
	FSHFS_TEST_FAILING_MOUNT_HANDLE_INITIALIZE,
	FSHFS_TEST_FAILING_MOUNT_HANDLE_SIGNAL_ABORT,
	FSHFS_TEST_FAILING_CLOSE
};

static int fshfs_test_failing_function = FSHFS_TEST_FAILING_NONE;

/* The values passed to and from the fuse functions
 */
static int fshfs_test_fuse_handle                       = 0;
static int fshfs_test_number_of_fuse_destroy_calls      = 0;
static int fshfs_test_number_of_fuse_unmount_calls      = 0;
static struct fuse_operations fshfs_test_fuse_operations;
static char fshfs_test_fuse_options[ 32 ];
static char fshfs_test_fuse_mount_point[ 32 ];

/* Records the fuse operations and options
 * Returns a fuse handle
 */
static struct fuse *fshfs_test_fuse_new_handle(
                     struct fuse_args *arguments,
                     const struct fuse_operations *operations )
{
	fshfs_test_fuse_operations = *operations;

	if( arguments->argc == 3 )
	{
		snprintf(
		 fshfs_test_fuse_options,
		 32,
		 "%s %s",
		 arguments->argv[ 1 ],
		 arguments->argv[ 2 ] );
	}
	return( (struct fuse *) &fshfs_test_fuse_handle );
}

#if defined( HAVE_LIBFUSE3 )

/* Creates a fuse handle
 * Returns a fuse handle
 */
static struct fuse *fshfs_test_fuse_new(
                     struct fuse_args *arguments,
                     const struct fuse_operations *operations,
                     size_t operations_size FSHFS_TEST_ATTRIBUTE_UNUSED,
                     void *private_data FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( operations_size )
	FSHFS_TEST_UNREFERENCED_PARAMETER( private_data )

	return( fshfs_test_fuse_new_handle(
	         arguments,
	         operations ) );
}

/* Records the mount point
 * Returns 0
 */
static int fshfs_test_fuse_mount(
            struct fuse *fuse_handle FSHFS_TEST_ATTRIBUTE_UNUSED,
            const char *mount_point )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	snprintf(
	 fshfs_test_fuse_mount_point,
	 32,
	 "%s",
	 mount_point );

	return( 0 );
}

/* Counts the number of unmount calls
 */
static void fshfs_test_fuse_unmount(
             struct fuse *fuse_handle FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fshfs_test_number_of_fuse_unmount_calls++;
}

#else

/* Records the mount point
 * Returns a fuse channel
 */
static struct fuse_chan *fshfs_test_fuse_mount(
                          const char *mount_point,
                          struct fuse_args *arguments FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( arguments )

	snprintf(
	 fshfs_test_fuse_mount_point,
	 32,
	 "%s",
	 mount_point );

	return( (struct fuse_chan *) &fshfs_test_fuse_handle );
}

/* Creates a fuse handle
 * Returns a fuse handle
 */
static struct fuse *fshfs_test_fuse_new(
                     struct fuse_chan *channel FSHFS_TEST_ATTRIBUTE_UNUSED,
                     struct fuse_args *arguments,
                     const struct fuse_operations *operations,
                     size_t operations_size FSHFS_TEST_ATTRIBUTE_UNUSED,
                     void *private_data FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( channel )
	FSHFS_TEST_UNREFERENCED_PARAMETER( operations_size )
	FSHFS_TEST_UNREFERENCED_PARAMETER( private_data )

	return( fshfs_test_fuse_new_handle(
	         arguments,
	         operations ) );
}

/* Counts the number of unmount calls
 */
static void fshfs_test_fuse_unmount(
             const char *mount_point FSHFS_TEST_ATTRIBUTE_UNUSED,
             struct fuse_chan *channel FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( mount_point )
	FSHFS_TEST_UNREFERENCED_PARAMETER( channel )

	fshfs_test_number_of_fuse_unmount_calls++;
}

#endif /* defined( HAVE_LIBFUSE3 ) */

static int fshfs_test_fuse_daemonize(
            int foreground FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( foreground )

	return( 0 );
}

/* Ends the fuse loop immediately
 * Returns 0
 */
static int fshfs_test_fuse_loop(
            struct fuse *fuse_handle FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	return( 0 );
}

/* Counts the number of destroy calls
 */
static void fshfs_test_fuse_destroy(
             struct fuse *fuse_handle FSHFS_TEST_ATTRIBUTE_UNUSED )
{
	FSHFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fshfs_test_number_of_fuse_destroy_calls++;
}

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

/* Calls mount_handle_initialize or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_mount_handle_initialize(
            mount_handle_t **mount_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_MOUNT_HANDLE_INITIALIZE )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_mount_handle_initialize: failing." );

		return( -1 );
	}
	return( mount_handle_initialize(
	        mount_handle,
	        error ) );
}

/* Calls mount_handle_signal_abort or fails
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_mount_handle_signal_abort(
            mount_handle_t *mount_handle,
            libcerror_error_t **error )
{
	if( fshfs_test_failing_function == FSHFS_TEST_FAILING_MOUNT_HANDLE_SIGNAL_ABORT )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "fshfs_test_mount_handle_signal_abort: failing." );

		return( -1 );
	}
	return( mount_handle_signal_abort(
	        mount_handle,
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

#define mount_handle_initialize( mount_handle, error ) \
	fshfs_test_mount_handle_initialize( mount_handle, error )

#define mount_handle_signal_abort( mount_handle, error ) \
	fshfs_test_mount_handle_signal_abort( mount_handle, error )

#define close( file_descriptor ) \
	fshfs_test_close( file_descriptor )

#undef fuse_daemonize
#define fuse_daemonize( foreground ) \
	fshfs_test_fuse_daemonize( foreground )

#undef fuse_destroy
#define fuse_destroy( fuse_handle ) \
	fshfs_test_fuse_destroy( fuse_handle )

#undef fuse_loop
#define fuse_loop( fuse_handle ) \
	fshfs_test_fuse_loop( fuse_handle )

#undef fuse_mount
#undef fuse_new
#undef fuse_unmount

#if defined( HAVE_LIBFUSE3 )
#define fuse_mount( fuse_handle, mount_point ) \
	fshfs_test_fuse_mount( fuse_handle, mount_point )

#define fuse_new( arguments, operations, operations_size, private_data ) \
	fshfs_test_fuse_new( arguments, operations, operations_size, private_data )

#define fuse_unmount( fuse_handle ) \
	fshfs_test_fuse_unmount( fuse_handle )

#else
#define fuse_mount( mount_point, arguments ) \
	fshfs_test_fuse_mount( mount_point, arguments )

#define fuse_new( channel, arguments, operations, operations_size, private_data ) \
	fshfs_test_fuse_new( channel, arguments, operations, operations_size, private_data )

#define fuse_unmount( mount_point, channel ) \
	fshfs_test_fuse_unmount( mount_point, channel )

#endif /* defined( HAVE_LIBFUSE3 ) */

#define main fshfsmount_main

#include "../fshfstools/fshfsmount.c"

#undef main

/* Tests the main function of fshfsmount
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_fshfsmount_main(
     void )
{
	struct
	{
		int failing_function;
		int expected_exit_code;
		int number_of_arguments;
		const char *arguments[ 7 ];
		int expected_is_mounted;

	} test_values[ 14 ] = {
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 1, { "-h" }, 0 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 1, { "-V" }, 0 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 1, { "-Z" }, 0 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 0, { NULL }, 0 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 1, { "fshfs_test_tools_fshfsmount.hfs" }, 0 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 2, { "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 1 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 5, { "-v", "-o", "0", "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 1 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_SUCCESS, 4, { "-X", "ro", "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 1 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 4, { "-o", "bad", "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 0 },
		{ FSHFS_TEST_FAILING_NONE, EXIT_FAILURE, 2, { "nonexistent.hfs", "mount_point" }, 0 },
		{ FSHFS_TEST_FAILING_LIBCLOCALE_INITIALIZE, EXIT_FAILURE, 2, { "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 0 },
		{ FSHFS_TEST_FAILING_FSHFSTOOLS_OUTPUT_INITIALIZE, EXIT_FAILURE, 2, { "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 0 },
		{ FSHFS_TEST_FAILING_FSHFSTOOLS_GETOPT_GET_OPTIONS_STRING, EXIT_FAILURE, 2, { "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 0 },
		{ FSHFS_TEST_FAILING_MOUNT_HANDLE_INITIALIZE, EXIT_FAILURE, 2, { "fshfs_test_tools_fshfsmount.hfs", "mount_point" }, 0 }
	};
	char *argv[ 9 ];

	libcerror_error_t *error = NULL;
	int argument_index       = 0;
	int result               = 0;
	int test_number          = 0;
	void *memset_result      = NULL;

	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          "fshfs_test_tools_fshfsmount.hfs",
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 14;
	     test_number++ )
	{
		argv[ 0 ] = "fshfsmount";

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
		memset_result = memory_set(
		                 &fshfs_test_fuse_operations,
		                 0,
		                 sizeof( struct fuse_operations ) );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		fshfs_test_fuse_options[ 0 ]            = 0;
		fshfs_test_fuse_mount_point[ 0 ]        = 0;
		fshfs_test_number_of_fuse_destroy_calls = 0;
		fshfs_test_number_of_fuse_unmount_calls = 0;
		fshfs_test_failing_function             = test_values[ test_number ].failing_function;

		result = fshfs_test_redirect_output();

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fshfsmount_main(
		          test_values[ test_number ].number_of_arguments + 1,
		          argv );

		fshfs_test_restore_output();

		fshfs_test_failing_function = FSHFS_TEST_FAILING_NONE;

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "exit_code",
		 result,
		 test_values[ test_number ].expected_exit_code );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "number_of_fuse_destroy_calls",
		 fshfs_test_number_of_fuse_destroy_calls,
		 test_values[ test_number ].expected_is_mounted );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "number_of_fuse_unmount_calls",
		 fshfs_test_number_of_fuse_unmount_calls,
		 test_values[ test_number ].expected_is_mounted );

		/* A successful run registers the fuse operations and leaves the mount handle
		 * to be freed by the destroy operation
		 */
		if( test_values[ test_number ].expected_is_mounted != 0 )
		{
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "operations",
			 (int) ( ( fshfs_test_fuse_operations.open == &mount_fuse_open )
			      && ( fshfs_test_fuse_operations.read == &mount_fuse_read )
			      && ( fshfs_test_fuse_operations.release == &mount_fuse_release )
			      && ( fshfs_test_fuse_operations.getxattr == &mount_fuse_getxattr )
			      && ( fshfs_test_fuse_operations.listxattr == &mount_fuse_listxattr )
			      && ( fshfs_test_fuse_operations.opendir == &mount_fuse_opendir )
			      && ( fshfs_test_fuse_operations.readdir == &mount_fuse_readdir )
			      && ( fshfs_test_fuse_operations.releasedir == &mount_fuse_releasedir )
			      && ( fshfs_test_fuse_operations.getattr == &mount_fuse_getattr )
			      && ( fshfs_test_fuse_operations.readlink == &mount_fuse_readlink )
			      && ( fshfs_test_fuse_operations.destroy == &mount_fuse_destroy ) ),
			 1 );

			result = narrow_string_compare(
			          fshfs_test_fuse_mount_point,
			          "mount_point",
			          12 );

			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			if( test_values[ test_number ].arguments[ 0 ][ 1 ] == 'X' )
			{
				result = narrow_string_compare(
				          fshfs_test_fuse_options,
				          "-o ro",
				          6 );
			}
			else
			{
				result = (int) fshfs_test_fuse_options[ 0 ];
			}
			FSHFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			FSHFS_TEST_ASSERT_IS_NOT_NULL(
			 "fshfsmount_mount_handle",
			 fshfsmount_mount_handle );

			fshfs_test_fuse_operations.destroy(
			 NULL );
		}
		FSHFS_TEST_ASSERT_IS_NULL(
		 "fshfsmount_mount_handle",
		 fshfsmount_mount_handle );
	}
	remove(
	 "fshfs_test_tools_fshfsmount.hfs" );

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
	 "fshfs_test_tools_fshfsmount.hfs" );

	return( 0 );
}

/* Tests the signal handler of fshfsmount
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_fshfsmount_signal_handler(
     void )
{
	int failing_functions[ 3 ] = {
		FSHFS_TEST_FAILING_NONE,
		FSHFS_TEST_FAILING_MOUNT_HANDLE_SIGNAL_ABORT,
		FSHFS_TEST_FAILING_CLOSE };

	libcerror_error_t *error = NULL;
	int result               = 0;
	int saved_stdin          = -1;
	int test_number          = 0;

	result = mount_handle_initialize(
	          &fshfsmount_mount_handle,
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
		fshfsmount_abort            = 0;

		result = fshfs_test_redirect_output();

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fshfsmount_signal_handler(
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
		 "fshfsmount_abort",
		 fshfsmount_abort,
		 1 );
	}
	result = mount_handle_free(
	          &fshfsmount_mount_handle,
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
	if( fshfsmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &fshfsmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( FSHFS_TEST_TOOLS_FSHFSMOUNT ) */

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

#if defined( FSHFS_TEST_TOOLS_FSHFSMOUNT )

	FSHFS_TEST_RUN(
	 "fshfsmount_main",
	 fshfs_test_tools_fshfsmount_main );

	FSHFS_TEST_RUN(
	 "fshfsmount_signal_handler",
	 fshfs_test_tools_fshfsmount_signal_handler );

#endif /* defined( FSHFS_TEST_TOOLS_FSHFSMOUNT ) */

	return( EXIT_SUCCESS );

#if defined( FSHFS_TEST_TOOLS_FSHFSMOUNT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( FSHFS_TEST_TOOLS_FSHFSMOUNT ) */
}
