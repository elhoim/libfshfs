/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_CLOCK_GETTIME )
#include <time.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FSHFS_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( FSHFS_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FSHFS_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "fshfs_test_function_hooks.h"

#if defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

#if defined( HAVE_CLOCK_GETTIME )

static int (*fshfs_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int fshfs_test_clock_gettime_attempts_before_fail                           = -1;

/* Custom clock_gettime for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( fshfs_test_real_clock_gettime == NULL )
	{
		fshfs_test_real_clock_gettime = dlsym(
		                                 RTLD_NEXT,
		                                 "clock_gettime" );

		if( fshfs_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( fshfs_test_clock_gettime_attempts_before_fail == 0 )
	{
		fshfs_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fshfs_test_clock_gettime_attempts_before_fail > 0 )
	{
		fshfs_test_clock_gettime_attempts_before_fail--;
	}
	return( fshfs_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

static int (*fshfs_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int fshfs_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( fshfs_test_real_vfprintf == NULL )
	{
		fshfs_test_real_vfprintf = dlsym(
		                            RTLD_NEXT,
		                            "vfprintf" );

		if( fshfs_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( fshfs_test_fprintf_attempts_before_fail == 0 )
	{
		fshfs_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fshfs_test_fprintf_attempts_before_fail > 0 )
	{
		fshfs_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = fshfs_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*fshfs_test_real_fclose)( FILE * ) = NULL;
int fshfs_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( fshfs_test_real_fclose == NULL )
	{
		fshfs_test_real_fclose = dlsym(
		                          RTLD_NEXT,
		                          "fclose" );

		if( fshfs_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( fshfs_test_fclose_attempts_before_fail == 0 )
	{
		fshfs_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( fshfs_test_fclose_attempts_before_fail > 0 )
	{
		fshfs_test_fclose_attempts_before_fail--;
	}
	return( fshfs_test_real_fclose(
	         stream ) );
}

static int (*fshfs_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int fshfs_test_setvbuf_attempts_before_fail                          = -1;

/* Custom setvbuf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or a non-zero value on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( fshfs_test_real_setvbuf == NULL )
	{
		fshfs_test_real_setvbuf = dlsym(
		                           RTLD_NEXT,
		                           "setvbuf" );

		if( fshfs_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( fshfs_test_setvbuf_attempts_before_fail == 0 )
	{
		fshfs_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fshfs_test_setvbuf_attempts_before_fail > 0 )
	{
		fshfs_test_setvbuf_attempts_before_fail--;
	}
	return( fshfs_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*fshfs_test_sighandler_t)( int );

static fshfs_test_sighandler_t (*fshfs_test_real_signal)( int, fshfs_test_sighandler_t ) = NULL;
int fshfs_test_signal_attempts_before_fail                                               = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
fshfs_test_sighandler_t signal(
                         int signum,
                         fshfs_test_sighandler_t handler )
{
	if( fshfs_test_real_signal == NULL )
	{
		fshfs_test_real_signal = dlsym(
		                          RTLD_NEXT,
		                          "signal" );

		if( fshfs_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( fshfs_test_signal_attempts_before_fail == 0 )
	{
		fshfs_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( fshfs_test_signal_attempts_before_fail > 0 )
	{
		fshfs_test_signal_attempts_before_fail--;
	}
	return( fshfs_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( HAVE_FSHFS_TEST_FUNCTION_HOOKS ) */
