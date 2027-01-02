/*
 * Tools mount_fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#include "fshfs_test_data.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_rwlock.h"
#include "fshfs_test_unused.h"

#include "../fshfstools/mount_fuse.h"
#include "../fshfstools/mount_handle.h"

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && !defined( WINAPI )
#define FSHFS_TEST_TOOLS_MOUNT_FUSE	1
#include <fcntl.h>
#endif

/* The mount handle used by the mount_fuse functions
 */
mount_handle_t *fshfsmount_mount_handle = NULL;

#if defined( FSHFS_TEST_TOOLS_MOUNT_FUSE )

#if !defined( ENODATA )
#define ENODATA ENOATTR
#endif

#define FSHFS_TEST_TOOLS_MOUNT_FUSE_FILENAME	"fshfs_test_tools_mount_fuse.hfs"

#if defined( HAVE_LIBFUSE3 )
#define FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR( path, stat_info ) mount_fuse_getattr( path, stat_info, NULL )
#else
#define FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR( path, stat_info ) mount_fuse_getattr( path, stat_info )
#endif

#if defined( HAVE_LIBFUSE3 )
#define FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR( path, buffer, filler, file_info ) mount_fuse_readdir( path, buffer, filler, 0, file_info, (enum fuse_readdir_flags) 0 )
#else
#define FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR( path, buffer, filler, file_info ) mount_fuse_readdir( path, buffer, filler, 0, file_info )
#endif

/* The names passed to the directory filler
 */
static char fshfs_test_tools_mount_fuse_names[ 256 ];

/* The number of directory filler calls before the filler fails or -1 to not fail
 */
static int fshfs_test_tools_mount_fuse_filler_calls_before_fail = -1;

/* Directory filler that stores the names separated by "|"
 * Returns 0 if successful or 1 if the buffer is full
 */
static int fshfs_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info FSHFS_TEST_ATTRIBUTE_UNUSED,
#if defined( HAVE_LIBFUSE3 )
            off_t offset FSHFS_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags FSHFS_TEST_ATTRIBUTE_UNUSED )
#else
            off_t offset FSHFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	size_t length = 0;

	FSHFS_TEST_UNREFERENCED_PARAMETER( stat_info )
	FSHFS_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	FSHFS_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	if( fshfs_test_tools_mount_fuse_filler_calls_before_fail == 0 )
	{
		return( 1 );
	}
	else if( fshfs_test_tools_mount_fuse_filler_calls_before_fail > 0 )
	{
		fshfs_test_tools_mount_fuse_filler_calls_before_fail--;
	}
	length = narrow_string_length(
	          (char *) buffer );

	if( ( length + narrow_string_length(
	                name ) + 2 ) > 256 )
	{
		return( 1 );
	}
	snprintf(
	 &( ( (char *) buffer )[ length ] ),
	 256 - length,
	 "%s|",
	 name );

	return( 0 );
}

/* Opens the mount handle used by the mount_fuse functions
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_tools_mount_fuse_open_mount_handle(
            const system_character_t *filename,
            libcerror_error_t **error )
{
	if( mount_handle_initialize(
	     &fshfsmount_mount_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( mount_handle_open(
	     fshfsmount_mount_handle,
	     filename,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;
	void *memset_result      = NULL;

	memset_result = memory_set(
	                 &stat_info,
	                 0,
	                 sizeof( mount_fuse_stat_t ) );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x41ed,
	          (int64_t) 2000000000LL,
	          (int64_t) 3000000000LL,
	          (int64_t) 4000000000LL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1234 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.st_mode,
	 0x41ed );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 2 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 3 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 4 );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x81a4,
	          0,
	          0,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0x81a4,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x81a4,
	          0,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse operations
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_fuse_operations(
     void )
{
	struct fuse_file_info file_info;

	mount_fuse_stat_t stat_info;

	char buffer[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;
	void *memset_result      = NULL;

	result = fshfs_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( FSHFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr
	 */
	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR(
	          "/hello.txt",
	          &stat_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 4111 );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR(
	          "/subdir",
	          &stat_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) ( stat_info.st_mode & 0xf000 ),
	 0x4000 );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR(
	          "/bogus",
	          &stat_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR(
	          NULL,
	          &stat_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR(
	          "/hello.txt",
	          NULL );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_open, mount_fuse_read and mount_fuse_release
	 */
	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/hello.txt",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/hello.txt",
	          NULL );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bogus",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          5,
	          0,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/hello.txt",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/hello.txt",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          5,
	          7,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 5 );

	result = memory_compare(
	          buffer,
	          "HFS+ ",
	          5 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          5,
	          -1,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          5,
	          0,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          5,
	          0,
	          NULL );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/hello.txt",
	          NULL );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/hello.txt",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test mount_fuse_getxattr
	 */
	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "user.inline",
	          NULL,
	          0 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 8 );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "user.inline",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 8 );

	result = memory_compare(
	          buffer,
	          "attr_val",
	          8 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "bogus",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENODATA );

	result = mount_fuse_getxattr(
	          "/bogus",
	          "user.inline",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_getxattr(
	          NULL,
	          "user.inline",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          NULL,
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "user.inline",
	          buffer,
	          (size_t) INT_MAX + 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_listxattr
	 */
	result = mount_fuse_listxattr(
	          "/hello.txt",
	          NULL,
	          0 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 22 );

	result = mount_fuse_listxattr(
	          "/hello.txt",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 22 );

	result = memory_compare(
	          buffer,
	          "user.fork\0user.inline",
	          22 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_listxattr(
	          "/hello.txt",
	          buffer,
	          12 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_listxattr(
	          "/bogus",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_listxattr(
	          NULL,
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_listxattr(
	          "/hello.txt",
	          NULL,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_listxattr(
	          "/hello.txt",
	          buffer,
	          (size_t) INT_MAX + 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_readlink
	 */
	result = mount_fuse_readlink(
	          "/link.txt",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          buffer,
	          "/hello.txt",
	          11 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_readlink(
	          "/link.txt",
	          buffer,
	          4 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_readlink(
	          "/bogus",
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_readlink(
	          NULL,
	          buffer,
	          64 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_destroy
	 */
	mount_fuse_destroy(
	 NULL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "fshfsmount_mount_handle",
	 fshfsmount_mount_handle );

	mount_fuse_destroy(
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

/* Tests the mount_fuse directory operations
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_fuse_directory_operations(
     void )
{
	struct fuse_file_info file_info;

	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int filler_call          = 0;
	int result               = 0;
	void *memset_result      = NULL;

	result = fshfs_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( FSHFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
	          "/",
	          fshfs_test_tools_mount_fuse_names,
	          fshfs_test_tools_mount_fuse_filler,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bogus",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	fshfs_test_tools_mount_fuse_names[ 0 ] = 0;

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
	          "/",
	          fshfs_test_tools_mount_fuse_names,
	          fshfs_test_tools_mount_fuse_filler,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          fshfs_test_tools_mount_fuse_names,
	          ".|..|hello.txt|link.txt|subdir|zfile.txt|",
	          42 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test a directory filler that fails on the ".", ".." and first sub entry
	 */
	for( filler_call = 0;
	     filler_call < 3;
	     filler_call++ )
	{
		fshfs_test_tools_mount_fuse_names[ 0 ]               = 0;
		fshfs_test_tools_mount_fuse_filler_calls_before_fail = filler_call;

		result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
		          "/",
		          fshfs_test_tools_mount_fuse_names,
		          fshfs_test_tools_mount_fuse_filler,
		          &file_info );

		fshfs_test_tools_mount_fuse_filler_calls_before_fail = -1;

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
	          "/",
	          fshfs_test_tools_mount_fuse_names,
	          NULL,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
	          NULL,
	          fshfs_test_tools_mount_fuse_names,
	          fshfs_test_tools_mount_fuse_filler,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
	          "/",
	          fshfs_test_tools_mount_fuse_names,
	          fshfs_test_tools_mount_fuse_filler,
	          NULL );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_filldir(
	          fshfs_test_tools_mount_fuse_names,
	          NULL,
	          "name",
	          &stat_info,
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

	mount_fuse_destroy(
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

/* Tests the mount_fuse functions with a file size that cannot be represented and
 * with a mount handle that has not been opened
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_fuse_invalid_values(
     void )
{
	struct fuse_file_info file_info;

	mount_fuse_stat_t stat_info;

	const system_character_t *filename = _SYSTEM_STRING( "fshfs_test_tools_mount_fuse_size.hfs" );
	libcerror_error_t *error           = NULL;
	uint8_t *image                     = NULL;
	size_t image_offset                = 0;
	int result                         = 0;
	void *memset_result                = NULL;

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

	/* Set the most significant byte of the data fork size of hello.txt
	 */
	image_offset = fshfs_test_data_get_catalog_record_data_offset(
	                image,
	                FSHFS_TEST_DATA_HELLO_TXT_RECORD_INDEX );

	image[ image_offset + 88 ] = 0xff;

	result = fshfs_test_data_write_file(
	          filename,
	          image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fshfs_test_tools_mount_fuse_open_mount_handle(
	          filename,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR(
	          "/hello.txt",
	          &stat_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fshfs_test_tools_mount_fuse_names[ 0 ] = 0;

	result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
	          "/",
	          fshfs_test_tools_mount_fuse_names,
	          fshfs_test_tools_mount_fuse_filler,
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	/* Test destroy with a mount handle that has not been opened
	 */
	result = mount_handle_initialize(
	          &fshfsmount_mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "fshfsmount_mount_handle",
	 fshfsmount_mount_handle );

	result = mount_handle_free(
	          &fshfsmount_mount_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	remove(
	 "fshfs_test_tools_mount_fuse_size.hfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	mount_fuse_destroy(
	 NULL );

	if( fshfsmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &fshfsmount_mount_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	remove(
	 "fshfs_test_tools_mount_fuse_size.hfs" );

	return( 0 );
}

/* The operations used to test failing functions
 */
enum FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATIONS
{
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_GETATTR,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_OPENDIR,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READDIR,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_OPEN,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READ,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_GETXATTR,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_LISTXATTR,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READLINK,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_RELEASE,
	FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_RELEASEDIR
};

/* Runs a single mount_fuse operation
 * Returns the return value of the operation
 */
static int fshfs_test_tools_mount_fuse_run_operation(
            int operation,
            struct fuse_file_info *file_info )
{
	mount_fuse_stat_t stat_info;

	char buffer[ 64 ];

	int result = 0;

	switch( operation )
	{
		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_GETATTR:
			result = FSHFS_TEST_TOOLS_MOUNT_FUSE_GETATTR(
			          "/subdir",
			          &stat_info );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_OPENDIR:
			result = mount_fuse_opendir(
			          "/subdir",
			          file_info );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READDIR:
			fshfs_test_tools_mount_fuse_names[ 0 ] = 0;

			result = FSHFS_TEST_TOOLS_MOUNT_FUSE_READDIR(
			          "/subdir",
			          fshfs_test_tools_mount_fuse_names,
			          fshfs_test_tools_mount_fuse_filler,
			          file_info );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_OPEN:
			result = mount_fuse_open(
			          "/hello.txt",
			          file_info );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READ:
			result = mount_fuse_read(
			          "/hello.txt",
			          buffer,
			          5,
			          0,
			          file_info );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_GETXATTR:
			/* A name that does not exist
			 */
			result = mount_fuse_getxattr(
			          "/hello.txt",
			          "bogus",
			          buffer,
			          64 );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_LISTXATTR:
			result = mount_fuse_listxattr(
			          "/hello.txt",
			          buffer,
			          64 );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READLINK:
			result = mount_fuse_readlink(
			          "/link.txt",
			          buffer,
			          64 );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_RELEASE:
			result = mount_fuse_release(
			          "/hello.txt",
			          file_info );
			break;

		case FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_RELEASEDIR:
			result = mount_fuse_releasedir(
			          "/subdir",
			          file_info );
			break;

		default:
			break;
	}
	return( result );
}

/* Tests the mount_fuse operations while functions they depend on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_tools_mount_fuse_failing_functions(
     void )
{
	struct fuse_file_info file_info;

	/* The expected return value of the operations, in the order of the operation values
	 */
	int expected_results[ 10 ] = { 0, 0, 0, 0, 5, -ENODATA, 22, 0, 0, 0 };

	int *fault_counters[ 8 ];

	libcerror_error_t *error   = NULL;
	int attempt                = 0;
	int fault_index            = 0;
	int fault_was_used         = 0;
	int number_of_faults       = 0;
	int operation              = 0;
	int result                 = 0;
	void *memset_result        = NULL;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	fault_counters[ number_of_faults++ ] = &fshfs_test_malloc_attempts_before_fail;
	fault_counters[ number_of_faults++ ] = &fshfs_test_memset_attempts_before_fail;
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
	for( operation = 0;
	     operation < 10;
	     operation++ )
	{
		for( fault_index = 0;
		     fault_index < number_of_faults;
		     fault_index++ )
		{
			attempt = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
			/* The first allocation of readdir and the first memory_set of getattr
			 * return errno, which is not checked here
			 */
			if( ( ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READDIR )
			  &&  ( fault_counters[ fault_index ] == &fshfs_test_malloc_attempts_before_fail ) )
			 || ( ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_GETATTR )
			  &&  ( fault_counters[ fault_index ] == &fshfs_test_memset_attempts_before_fail ) ) )
			{
				attempt = 1;
			}
#endif
			do
			{
				result = fshfs_test_tools_mount_fuse_open_mount_handle(
				          _SYSTEM_STRING( FSHFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				memset_result = memory_set(
				                 &file_info,
				                 0,
				                 sizeof( struct fuse_file_info ) );

				FSHFS_TEST_ASSERT_IS_NOT_NULL(
				 "memset_result",
				 memset_result );

				if( ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READDIR )
				 || ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_RELEASEDIR ) )
				{
					result = mount_fuse_opendir(
					          "/subdir",
					          &file_info );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				else if( ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READ )
				      || ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_RELEASE ) )
				{
					result = mount_fuse_open(
					          "/hello.txt",
					          &file_info );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				*( fault_counters[ fault_index ] ) = attempt;

				result = fshfs_test_tools_mount_fuse_run_operation(
				          operation,
				          &file_info );

				fault_was_used = ( *( fault_counters[ fault_index ] ) == -1 );

				*( fault_counters[ fault_index ] ) = -1;

				/* A failure to look up the compression attribute of a file is currently
				 * not returned, hence readdir, open and read can still succeed
				 */
				if( ( fault_was_used == 0 )
				 || ( ( result == expected_results[ operation ] )
				  &&  ( ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READDIR )
				   ||   ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_OPEN )
				   ||   ( operation == FSHFS_TEST_TOOLS_MOUNT_FUSE_OPERATION_READ ) ) ) )
				{
					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 expected_results[ operation ] );
				}
				else
				{
					FSHFS_TEST_ASSERT_LESS_THAN_INT(
					 "result",
					 result,
					 0 );
				}
				if( file_info.fh != 0 )
				{
					result = mount_fuse_release(
					          "/hello.txt",
					          &file_info );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				mount_fuse_destroy(
				 NULL );

				FSHFS_TEST_ASSERT_IS_NULL(
				 "fshfsmount_mount_handle",
				 fshfsmount_mount_handle );

				attempt++;
			}
			while( fault_was_used != 0 );
		}
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	fprintf(
	 stdout,
	 "operation: %d fault: %d attempt: %d\n",
	 operation,
	 fault_index,
	 attempt );

	mount_fuse_destroy(
	 NULL );

	return( 0 );
}

#endif /* defined( FSHFS_TEST_TOOLS_MOUNT_FUSE ) */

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
#if defined( FSHFS_TEST_TOOLS_MOUNT_FUSE )
	libcerror_error_t *error = NULL;
	int result               = 0;
#endif

	FSHFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSHFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( FSHFS_TEST_TOOLS_MOUNT_FUSE )

	result = fshfs_test_data_write_synthetic_hfsplus_file(
	          _SYSTEM_STRING( FSHFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 fshfs_test_tools_mount_fuse_set_stat_info );

	FSHFS_TEST_RUN(
	 "mount_fuse_operations",
	 fshfs_test_tools_mount_fuse_operations );

	FSHFS_TEST_RUN(
	 "mount_fuse_directory_operations",
	 fshfs_test_tools_mount_fuse_directory_operations );

	FSHFS_TEST_RUN(
	 "mount_fuse_invalid_values",
	 fshfs_test_tools_mount_fuse_invalid_values );

	FSHFS_TEST_RUN(
	 "mount_fuse_failing_functions",
	 fshfs_test_tools_mount_fuse_failing_functions );

	remove(
	 FSHFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

#endif /* defined( FSHFS_TEST_TOOLS_MOUNT_FUSE ) */

	return( EXIT_SUCCESS );

#if defined( FSHFS_TEST_TOOLS_MOUNT_FUSE )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 FSHFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( EXIT_FAILURE );

#endif /* defined( FSHFS_TEST_TOOLS_MOUNT_FUSE ) */
}
