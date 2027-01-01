/*
 * Library file_entry type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_data.h"
#include "fshfs_test_functions.h"
#include "fshfs_test_libbfio.h"
#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_libuna.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_rwlock.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_attribute_record.h"
#include "../libfshfs/libfshfs_compressed_data_header.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_directory_entry.h"
#include "../libfshfs/libfshfs_directory_record.h"
#include "../libfshfs/libfshfs_extended_attribute.h"
#include "../libfshfs/libfshfs_extent.h"
#include "../libfshfs/libfshfs_file_entry.h"
#include "../libfshfs/libfshfs_file_record.h"
#include "../libfshfs/libfshfs_file_system.h"
#include "../libfshfs/libfshfs_fork_descriptor.h"
#include "../libfshfs/libfshfs_io_handle.h"
#include "../libfshfs/libfshfs_libcdata.h"

#if !defined( LIBFSHFS_HAVE_BFIO )

LIBFSHFS_EXTERN \
int libfshfs_volume_open_file_io_handle(
     libfshfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfshfs_error_t **error );

#endif /* !defined( LIBFSHFS_HAVE_BFIO ) */

uint8_t fshfs_test_file_entry_record_data1[ 248 ] = {
	0x00, 0x02, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5e, 0xc9, 0xd3, 0xe6, 0x1f,
	0xc9, 0xd3, 0xe6, 0x1f, 0xc9, 0xd3, 0xe6, 0x1f, 0xc9, 0xd3, 0xe7, 0x78, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x81, 0x80, 0x00, 0x00, 0x00, 0x01,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xeb,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x38, 0xdf, 0x00, 0x00, 0x00, 0x01,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t fshfs_test_file_entry_name1[ 8 ] = {
	0x00, 'f', 0x00, 'i', 0x00, 'l', 0x00, 'e' };

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_file_entry_initialize and metadata getter functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_initialize(
     void )
{
	uint8_t utf8_name[ 16 ];
	uint16_t utf16_name[ 16 ];

	libcerror_error_t *error                    = NULL;
	libfshfs_directory_entry_t *directory_entry = NULL;
	libfshfs_file_entry_t *file_entry           = NULL;
	libfshfs_file_record_t *file_record         = NULL;
	libfshfs_file_system_t *file_system         = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	size64_t size                               = 0;
	size_t utf8_name_size                       = 0;
	size_t utf16_name_size                      = 0;
	uint32_t access_time                        = 0;
	uint32_t backup_time                        = 0;
	uint32_t creation_time                      = 0;
	uint32_t entry_modification_time            = 0;
	uint32_t group_identifier                   = 0;
	uint32_t identifier                         = 0;
	uint32_t modification_time                  = 0;
	uint32_t owner_identifier                   = 0;
	uint32_t parent_identifier                  = 0;
	uint16_t file_mode                          = 0;
	int number_of_sub_file_entries              = 0;
	int result                                  = 0;

	/* Initialize test fixtures
	 */
	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;
	io_handle->block_size       = 4096;

	result = libfshfs_file_system_initialize(
	          &file_system,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          fshfs_test_file_entry_record_data1,
	          248,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry->parent_identifier = 2;
	directory_entry->catalog_record    = (intptr_t *) file_record;
	directory_entry->record_type       = LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD;
	file_record                        = NULL;

	result = libfshfs_directory_entry_set_name(
	          directory_entry,
	          fshfs_test_file_entry_name1,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases before ownership transfer
	 */
	result = libfshfs_file_entry_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (libfshfs_file_entry_t *) 0x12345678UL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	file_entry = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular initialize (file_entry takes ownership of directory_entry)
	 */
	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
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

	directory_entry = NULL;

	/* Test metadata getters
	 */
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
	 (uint32_t) 0x5e );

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
	 (uint32_t) 2 );

	result = libfshfs_file_entry_get_creation_time(
	          file_entry,
	          &creation_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "creation_time",
	 creation_time,
	 (uint32_t) 0xc9d3e61fUL );

	result = libfshfs_file_entry_get_modification_time(
	          file_entry,
	          &modification_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_entry_modification_time(
	          file_entry,
	          &entry_modification_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_access_time(
	          file_entry,
	          &access_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_backup_time(
	          file_entry,
	          &backup_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	 (uint16_t) 0x8180 );

	result = libfshfs_file_entry_get_owner_identifier(
	          file_entry,
	          &owner_identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "owner_identifier",
	 owner_identifier,
	 (uint32_t) 0x63 );

	result = libfshfs_file_entry_get_group_identifier(
	          file_entry,
	          &group_identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "group_identifier",
	 group_identifier,
	 (uint32_t) 0x63 );

	result = libfshfs_file_entry_get_utf8_name_size(
	          file_entry,
	          &utf8_name_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_name_size",
	 utf8_name_size,
	 (size_t) 5 );

	result = libfshfs_file_entry_get_utf8_name(
	          file_entry,
	          utf8_name,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_name,
	          "file",
	          5 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf16_name_size(
	          file_entry,
	          &utf16_name_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_name_size",
	 utf16_name_size,
	 (size_t) 5 );

	result = libfshfs_file_entry_get_utf16_name(
	          file_entry,
	          utf16_name,
	          16,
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
	 (size64_t) 0xeb );

	/* Test error cases on getters
	 */
	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_file_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
	result = libfshfs_file_entry_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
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

	result = libfshfs_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_free(
	          &io_handle,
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
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_record != NULL )
	{
		libfshfs_file_record_free(
		 &file_record,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_file_entry getter functions on initialized entries
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_getters(
     void )
{
	uint8_t file_record_data[ 248 ];
	uint8_t name_data[ 8 ]                      = { 0, 'd', 0, 'e', 0, 'v', 0, '0' };
	uint16_t utf16_buffer[ 16 ];
	uint8_t data_buffer[ 16 ];
	uint8_t utf8_buffer[ 16 ];

	libcerror_error_t *error                    = NULL;
	libfshfs_data_stream_t *data_stream         = NULL;
	libfshfs_directory_entry_t *directory_entry = NULL;
	libfshfs_file_entry_t *file_entry           = NULL;
	libfshfs_file_record_t *file_record         = NULL;
	libfshfs_file_system_t *file_system         = NULL;
	libfshfs_io_handle_t *io_handle             = NULL;
	void *memset_result                         = NULL;
	off64_t extent_offset                       = 0;
	off64_t offset                              = 0;
	size64_t extent_size                        = 0;
	size64_t size                               = 0;
	size_t string_size                          = 0;
	ssize_t read_count                          = 0;
	uint32_t extent_flags                       = 0;
	uint32_t major_dev                          = 0;
	uint32_t minor_dev                          = 0;
	uint32_t value_32bit                        = 0;
	int value_int                               = 0;
	int result                                  = 0;

	memset_result = memory_set(
	                 file_record_data,
	                 0,
	                 248 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* HFS+ file record (0x0002), flags=0x0082, CNID=42, char device mode=0x21b6, special_permissions=0x03000001
	 */
	file_record_data[ 1 ]  = 0x02;
	file_record_data[ 3 ]  = 0x82;
	file_record_data[ 11 ] = 42;
	file_record_data[ 42 ] = 0x21;
	file_record_data[ 43 ] = 0xb6;
	file_record_data[ 44 ] = 0x03;
	file_record_data[ 47 ] = 0x01;
	file_record_data[ 71 ] = 0x55;

	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_system_initialize(
	          &file_system,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          file_record_data,
	          248,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_name(
	          directory_entry,
	          name_data,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_catalog_record(
	          directory_entry,
	          LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD,
	          (intptr_t *) file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_record = NULL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry = NULL;

	/* Test device_identifier, device_number, number_of_links, link_identifier
	 */
	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "device_identifier",
	 value_32bit,
	 (uint32_t) 0x03000001UL );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          &minor_dev,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "major_dev",
	 major_dev,
	 3 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "minor_dev",
	 minor_dev,
	 1 );

	result = libfshfs_file_entry_get_number_of_links(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_links",
	 value_32bit,
	 1 );

	result = libfshfs_file_entry_get_link_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test non-regular-file / non-symlink / no-resource-fork paths
	 */
	result = libfshfs_file_entry_has_resource_fork(
	          file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          &data_stream,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buffer,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buffer,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfshfs_file_entry_read_buffer(
	              file_entry,
	              data_buffer,
	              16,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buffer,
	              16,
	              0,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfshfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
	          &value_int,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test NULL output parameter errors with valid file_entry
	 */
	result = libfshfs_file_entry_get_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_file_entry(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_link_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_creation_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_entry_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_access_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_backup_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_added_time(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_file_mode(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_links(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_owner_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_group_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          NULL,
	          &minor_dev,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_buffer,
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_buffer,
	          1,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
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
	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_free(
	          &io_handle,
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
	if( data_stream != NULL )
	{
		libfshfs_data_stream_free(
		 &data_stream,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_record != NULL )
	{
		libfshfs_file_record_free(
		 &file_record,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

/* Tests the libfshfs_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_file_entry_free(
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

/* Tests NULL file_entry error handling across public file_entry functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_error_cases(
     void )
{
	uint16_t utf16_buffer[ 4 ]                          = { 'a', 0, 0, 0 };
	uint8_t buffer[ 4 ]                                 = { 'a', 0, 0, 0 };

	libcerror_error_t *error                            = NULL;
	libfshfs_data_stream_t *data_stream                 = NULL;
	libfshfs_extended_attribute_t *extended_attribute   = NULL;
	libfshfs_file_entry_t *other_entry                  = NULL;
	off64_t offset                                      = 0;
	size64_t size                                       = 0;
	size_t string_size                                  = 0;
	ssize_t read_count                                  = 0;
	int32_t posix_time                                  = 0;
	uint32_t value_32bit                                = 0;
	uint32_t value_32bit_2                              = 0;
	uint16_t value_16bit                                = 0;
	int value_int                                       = 0;
	int result                                          = 0;

	result = libfshfs_file_entry_get_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_file_entry(
	          NULL,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_link_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_creation_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_modification_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_entry_modification_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_access_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_backup_time(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_added_time(
	          NULL,
	          &posix_time,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_file_mode(
	          NULL,
	          &value_16bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_links(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_owner_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_group_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          NULL,
	          &value_32bit,
	          &value_32bit_2,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_name(
	          NULL,
	          buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_name(
	          NULL,
	          utf16_buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          NULL,
	          buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          NULL,
	          utf16_buffer,
	          4,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_resource_fork(
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_resource_fork(
	          NULL,
	          &data_stream,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          NULL,
	          &value_int,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          NULL,
	          0,
	          &extended_attribute,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_extended_attribute_by_utf8_name(
	          NULL,
	          buffer,
	          1,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buffer,
	          1,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          NULL,
	          buffer,
	          1,
	          &extended_attribute,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buffer,
	          1,
	          &extended_attribute,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &value_int,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          buffer,
	          1,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_buffer,
	          1,
	          &other_entry,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer(
	              NULL,
	              buffer,
	              4,
	              &error );
	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              4,
	              0,
	              &error );
	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );

	offset = libfshfs_file_entry_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_offset(
	          NULL,
	          &offset,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          NULL,
	          &size,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extents(
	          NULL,
	          &value_int,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          NULL,
	          0,
	          &offset,
	          &size,
	          &value_32bit,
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

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests compressed file entries (com.apple.decmpfs), extended attributes, and error cases
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_compressed_and_attributes(
     void )
{
	/* UTF-16 big-endian "com.apple.decmpfs" (17 chars = 34 bytes)
	 */
	uint8_t decmpfs_name[ 34 ] = {
		0, 'c', 0, 'o', 0, 'm', 0, '.', 0, 'a', 0, 'p', 0, 'p', 0, 'l',
		0, 'e', 0, '.', 0, 'd', 0, 'e', 0, 'c', 0, 'm', 0, 'p', 0, 'f',
		0, 's' };
	uint16_t decmpfs_utf16[ 18 ] = {
		'c', 'o', 'm', '.', 'a', 'p', 'p', 'l', 'e', '.', 'd', 'e', 'c', 'm', 'p', 'f',
		's', 0 };
	uint8_t file_record_data[ 248 ];
	uint8_t decmpfs_attr_data[ 39 ];
	uint8_t fork_attr_data[ 88 ];
	uint8_t name_data[ 8 ]                                  = { 0, 'c', 0, 'm', 0, 'p', 0, '1' };
	uint8_t read_buffer[ 16 ];

	libcerror_error_t *error                                = NULL;
	libfshfs_attribute_record_t *attribute_record           = NULL;
	libfshfs_directory_entry_t *cloned_directory_entry      = NULL;
	libfshfs_directory_entry_t *directory_entry             = NULL;
	libfshfs_extended_attribute_t *extended_attribute       = NULL;
	libfshfs_file_entry_t *file_entry                       = NULL;
	libfshfs_file_record_t *file_record                     = NULL;
	libfshfs_file_system_t *file_system                     = NULL;
	libfshfs_internal_file_entry_t *internal_file_entry     = NULL;
	libfshfs_io_handle_t *io_handle                         = NULL;
	void *memset_result                                     = NULL;
	size64_t size                                           = 0;
	ssize_t read_count                                      = 0;
	off64_t offset                                          = 0;
	int entry_index                                         = 0;
	int number_of_attributes                                = 0;
	int result                                              = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                         = 5;
	int number_of_memset_fail_tests                         = 2;
	int test_number                                         = 0;
#endif

	memset_result = memory_set(
	                 file_record_data,
	                 0,
	                 248 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* HFS+ regular file record (0x0002), CNID=50, mode=0x81a4 (regular file), empty data fork
	 */
	file_record_data[ 1 ]  = 0x02;
	file_record_data[ 3 ]  = 0x02;
	file_record_data[ 11 ] = 50;
	file_record_data[ 42 ] = 0x81;
	file_record_data[ 43 ] = 0xa4;

	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size = 4096;

	result = libfshfs_file_system_initialize(
	          &file_system,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Build inline com.apple.decmpfs attribute record:
	 * record_type=0x10, inline_data_size=23:
	 * header: "fpmc" (4), method=3 (LE 4), uncompressed_size=6 (LE 8), payload: 0xff + "Hello!" (7)
	 */
	memset_result = memory_set(
	                 decmpfs_attr_data,
	                 0,
	                 39 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	decmpfs_attr_data[ 3 ]  = 0x10;
	decmpfs_attr_data[ 15 ] = 23;
	decmpfs_attr_data[ 16 ] = 'f';
	decmpfs_attr_data[ 17 ] = 'p';
	decmpfs_attr_data[ 18 ] = 'm';
	decmpfs_attr_data[ 19 ] = 'c';
	decmpfs_attr_data[ 20 ] = 3;
	decmpfs_attr_data[ 24 ] = 6;
	decmpfs_attr_data[ 32 ] = 0xff;
	decmpfs_attr_data[ 33 ] = 'H';
	decmpfs_attr_data[ 34 ] = 'e';
	decmpfs_attr_data[ 35 ] = 'l';
	decmpfs_attr_data[ 36 ] = 'l';
	decmpfs_attr_data[ 37 ] = 'o';
	decmpfs_attr_data[ 38 ] = '!';

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          file_record_data,
	          248,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_name(
	          directory_entry,
	          name_data,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_catalog_record(
	          directory_entry,
	          LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD,
	          (intptr_t *) file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_record = NULL;

	/* Test file_entry_initialize with memory fault injection
	 */
#if defined( HAVE_FSHFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libfshfs_directory_entry_clone(
		          &cloned_directory_entry,
		          directory_entry,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          NULL,
		          file_system,
		          cloned_directory_entry,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				cloned_directory_entry = NULL;

				libfshfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			else if( cloned_directory_entry != NULL )
			{
				libfshfs_directory_entry_free(
				 &cloned_directory_entry,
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
			 "file_entry",
			 file_entry );

			libcerror_error_free(
			 &error );

			libfshfs_directory_entry_free(
			 &cloned_directory_entry,
			 NULL );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		result = libfshfs_directory_entry_clone(
		          &cloned_directory_entry,
		          directory_entry,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          NULL,
		          file_system,
		          cloned_directory_entry,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				cloned_directory_entry = NULL;

				libfshfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			else if( cloned_directory_entry != NULL )
			{
				libfshfs_directory_entry_free(
				 &cloned_directory_entry,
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
			 "file_entry",
			 file_entry );

			libcerror_error_free(
			 &error );

			libfshfs_directory_entry_free(
			 &cloned_directory_entry,
			 NULL );
		}
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	result = libfshfs_directory_entry_clone(
	          &cloned_directory_entry,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          cloned_directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	cloned_directory_entry = NULL;

	internal_file_entry = (libfshfs_internal_file_entry_t *) file_entry;

	/* Attach inline com.apple.decmpfs attribute record directly
	 */
	result = libcdata_array_initialize(
	          &( internal_file_entry->attributes ),
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_initialize(
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_read_data(
	          attribute_record,
	          decmpfs_attr_data,
	          39,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_set_name(
	          attribute_record,
	          decmpfs_name,
	          34,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          internal_file_entry->attributes,
	          &entry_index,
	          (intptr_t *) attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	attribute_record = NULL;

	/* Test extended attribute queries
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
	 1 );

	result = libfshfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.apple.decmpfs",
	          17,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          decmpfs_utf16,
	          17,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.apple.decmpfs",
	          17,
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

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          decmpfs_utf16,
	          17,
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

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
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

	/* Test reading inline decmpfs compressed file (size == 6, data == "Hello!")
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
	 (size64_t) 6 );

	read_count = libfshfs_file_entry_read_buffer(
	              file_entry,
	              read_buffer,
	              6,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 6 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  read_buffer,
	  "Hello!",
	  6 ),
	 0 );

	offset = libfshfs_file_entry_seek_offset(
	          file_entry,
	          2,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 2 );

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
	 (off64_t) 2 );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              read_buffer,
	              3,
	              1,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 3 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-inline com.apple.decmpfs attribute record (type 0x20 -> unsupported error)
	 */
	memset_result = memory_set(
	                 fork_attr_data,
	                 0,
	                 88 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	fork_attr_data[ 3 ] = 0x20;

	result = libfshfs_directory_entry_clone(
	          &cloned_directory_entry,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          cloned_directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	cloned_directory_entry = NULL;

	internal_file_entry = (libfshfs_internal_file_entry_t *) file_entry;

	result = libcdata_array_initialize(
	          &( internal_file_entry->attributes ),
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_initialize(
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_read_data(
	          attribute_record,
	          fork_attr_data,
	          88,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_set_name(
	          attribute_record,
	          decmpfs_name,
	          34,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          internal_file_entry->attributes,
	          &entry_index,
	          (intptr_t *) attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	attribute_record = NULL;

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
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

	/* Test non-decmpfs signature in com.apple.decmpfs (falls back to data fork size == 0)
	 */
	decmpfs_attr_data[ 16 ] = 'X';

	result = libfshfs_directory_entry_clone(
	          &cloned_directory_entry,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          cloned_directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	cloned_directory_entry = NULL;

	internal_file_entry = (libfshfs_internal_file_entry_t *) file_entry;

	result = libcdata_array_initialize(
	          &( internal_file_entry->attributes ),
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_initialize(
	          &attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_read_data(
	          attribute_record,
	          decmpfs_attr_data,
	          39,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_attribute_record_set_name(
	          attribute_record,
	          decmpfs_name,
	          34,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          internal_file_entry->attributes,
	          &entry_index,
	          (intptr_t *) attribute_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	attribute_record = NULL;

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
	 (size64_t) 0 );

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test internal_file_entry helper NULL error cases
	 */
	result = libfshfs_internal_file_entry_get_data_stream(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_internal_file_entry_get_symbolic_link_data(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_internal_file_entry_get_attributes(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_internal_file_entry_get_data_size(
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
	result = libfshfs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_free(
	          &io_handle,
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
	if( extended_attribute != NULL )
	{
		libfshfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( attribute_record != NULL )
	{
		libfshfs_attribute_record_free(
		 &attribute_record,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( cloned_directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &cloned_directory_entry,
		 NULL );
	}
	if( file_record != NULL )
	{
		libfshfs_file_record_free(
		 &file_record,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests symbolic links, resource forks, device nodes, compression methods, and getter errors
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_symlink_resource_and_getters(
     void )
{
	uint8_t block_data[ 1024 ];
	uint8_t file_record_data[ 248 ];
	uint8_t decmpfs_name[ 34 ] = {
		0, 'c', 0, 'o', 0, 'm', 0, '.', 0, 'a', 0, 'p', 0, 'p', 0, 'l',
		0, 'e', 0, '.', 0, 'd', 0, 'e', 0, 'c', 0, 'm', 0, 'p', 0, 'f',
		0, 's' };
	uint8_t decmpfs_attr_data[ 39 ];
	uint8_t name_data[ 6 ]                                = { 0, 'l', 0, 'n', 0, 'k' };
	uint8_t utf8_buffer[ 32 ];
	uint16_t utf16_buffer[ 32 ];
	uint8_t read_buffer[ 32 ];
	uint32_t compression_methods[ 9 ]                     = { 4, 5, 7, 8, 9, 10, 11, 12, 99 };

	libbfio_handle_t *file_io_handle                      = NULL;
	libcerror_error_t *error                              = NULL;
	libfshfs_attribute_record_t *attribute_record         = NULL;
	libfshfs_data_stream_t *resource_fork                 = NULL;
	libfshfs_directory_entry_t *directory_entry           = NULL;
	libfshfs_extended_attribute_t *extended_attribute     = NULL;
	libfshfs_file_entry_t *file_entry                     = NULL;
	libfshfs_file_entry_t *other_entry                    = NULL;
	libfshfs_file_record_t *file_record                   = NULL;
	libfshfs_file_system_t *file_system                   = NULL;
	libfshfs_internal_file_entry_t *internal_file_entry   = NULL;
	libfshfs_io_handle_t *io_handle                       = NULL;
	size_t string_size                                    = 0;
	size64_t size                                         = 0;
	ssize_t read_count                                    = 0;
	off64_t offset                                        = 0;
	uint32_t major_device_number                          = 0;
	uint32_t minor_device_number                          = 0;
	uint32_t value_32bit                                  = 0;
	uint16_t value_16bit                                  = 0;
	int entry_index                                       = 0;
	int method_index                                      = 0;
	int result                                            = 0;

	/* Prepare 1024-byte backing buffer with "/target/lnk" at block 1 (offset 512)
	 */
	if( memory_set(
	     block_data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( block_data[ 512 ] ),
	     "/target/lnk",
	     11 ) == NULL )
	{
		goto on_error;
	}
	result = fshfs_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          1024,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size = 512;

	result = libfshfs_file_system_initialize(
	          &file_system,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Symbolic link file entry (mode = 0xa1ff, data fork size = 11 at block 0, 1 block)
	 *    plus resource fork (size = 11 at block 0, 1 block)
	 */
	if( memory_set(
	     file_record_data,
	     0,
	     248 ) == NULL )
	{
		goto on_error;
	}
	file_record_data[ 1 ]   = 0x02;
	file_record_data[ 11 ]  = 60;
	file_record_data[ 42 ]  = 0xa1;
	file_record_data[ 43 ]  = 0xff;
	file_record_data[ 44 ]  = 0x01;
	file_record_data[ 47 ]  = 0x02;
	/* Data fork at offset 88: logical_size = 11, total_blocks = 1, extent 0 = (1, 1)
	 */
	file_record_data[ 95 ]  = 11;
	file_record_data[ 103 ] = 1;
	file_record_data[ 107 ] = 1;
	file_record_data[ 111 ] = 1;
	/* Resource fork at offset 168: logical_size = 11, total_blocks = 1, extent 0 = (1, 1)
	 */
	file_record_data[ 175 ] = 11;
	file_record_data[ 183 ] = 1;
	file_record_data[ 187 ] = 1;
	file_record_data[ 191 ] = 1;

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          file_record_data,
	          248,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_name(
	          directory_entry,
	          name_data,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_catalog_record(
	          directory_entry,
	          LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD,
	          (intptr_t *) file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_record = NULL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry = NULL;

	/* Test symbolic link getters (valid and error cases)
	 */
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
	 (size_t) 12 );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buffer,
	          32,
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

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 12 );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buffer,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test symlink NULL output errors
	 */
	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          NULL,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          NULL,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test resource fork (has_resource_fork, get_resource_fork, read, and error cases)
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

	read_count = libfshfs_data_stream_read_buffer(
	              resource_fork,
	              read_buffer,
	              11,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 11 );

	/* Error case: already-set resource_fork pointer and NULL output pointer
	 */
	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          &resource_fork,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_data_stream_free(
	          &resource_fork,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test NULL output pointer error cases on valid file_entry getters
	 */
	result = libfshfs_file_entry_get_identifier(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_identifier(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_file_entry(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	other_entry = (libfshfs_file_entry_t *) 0x12345678UL;

	result = libfshfs_file_entry_get_parent_file_entry(
	          file_entry,
	          &other_entry,
	          &error );
	other_entry = NULL;
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_link_identifier(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_creation_time(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_modification_time(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_entry_modification_time(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_access_time(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_backup_time(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_added_time(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_file_mode(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_links(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_owner_identifier(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_group_identifier(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_file_entry_get_utf8_name_size(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_name(
	          file_entry,
	          NULL,
	          32,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_name_size(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_name(
	          file_entry,
	          NULL,
	          32,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	extended_attribute = (libfshfs_extended_attribute_t *) 0x12345678UL;

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );
	extended_attribute = NULL;
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_buffer,
	          1,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	other_entry = (libfshfs_file_entry_t *) 0x12345678UL;

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &other_entry,
	          &error );
	other_entry = NULL;
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_buffer,
	          1,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_offset(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          NULL,
	          &size,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &offset,
	          NULL,
	          &value_32bit,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &offset,
	          &size,
	          NULL,
	          &error );
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	/* Test device node mode on the entry (block device 0x61b0)
	 */
	internal_file_entry            = (libfshfs_internal_file_entry_t *) file_entry;
	internal_file_entry->file_mode = LIBFSHFS_FILE_TYPE_BLOCK_DEVICE | 0x01b0;

	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          NULL,
	          &minor_device_number,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_file_mode(
	          file_entry,
	          &value_16bit,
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

	/* 2. Test compression method switch cases (4, 5, 7, 8, 9, 10, 11, 12, unsupported 99)
	 */
	for( method_index = 0;
	     method_index < 9;
	     method_index++ )
	{
		if( memory_set(
		     file_record_data,
		     0,
		     248 ) == NULL )
		{
			goto on_error;
		}
		file_record_data[ 1 ]   = 0x02;
		file_record_data[ 11 ]  = (uint8_t) ( 70 + method_index );
		file_record_data[ 42 ]  = 0x81;
		file_record_data[ 43 ]  = 0xa4;
		/* Resource fork at block 1, size 16 for resource-based methods (4, 8, 10, 12)
		 */
		file_record_data[ 175 ] = 16;
		file_record_data[ 183 ] = 1;
		file_record_data[ 187 ] = 1;
		file_record_data[ 191 ] = 1;

		result = libfshfs_file_record_initialize(
		          &file_record,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfshfs_file_record_read_data(
		          file_record,
		          file_record_data,
		          248,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfshfs_directory_entry_initialize(
		          &directory_entry,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfshfs_directory_entry_set_catalog_record(
		          directory_entry,
		          LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD,
		          (intptr_t *) file_record,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		file_record = NULL;

		result = libfshfs_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          file_io_handle,
		          file_system,
		          directory_entry,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		directory_entry     = NULL;
		internal_file_entry = (libfshfs_internal_file_entry_t *) file_entry;

		result = libcdata_array_initialize(
		          &( internal_file_entry->attributes ),
		          0,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( memory_set(
		     decmpfs_attr_data,
		     0,
		     39 ) == NULL )
		{
			goto on_error;
		}
		decmpfs_attr_data[ 3 ]  = 0x10;
		decmpfs_attr_data[ 15 ] = 23;
		decmpfs_attr_data[ 16 ] = 'f';
		decmpfs_attr_data[ 17 ] = 'p';
		decmpfs_attr_data[ 18 ] = 'm';
		decmpfs_attr_data[ 19 ] = 'c';
		decmpfs_attr_data[ 20 ] = (uint8_t) compression_methods[ method_index ];
		decmpfs_attr_data[ 24 ] = 6;
		decmpfs_attr_data[ 32 ] = 0xff;
		decmpfs_attr_data[ 33 ] = 'A';

		result = libfshfs_attribute_record_initialize(
		          &attribute_record,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfshfs_attribute_record_read_data(
		          attribute_record,
		          decmpfs_attr_data,
		          39,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfshfs_attribute_record_set_name(
		          attribute_record,
		          decmpfs_name,
		          34,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_append_entry(
		          internal_file_entry->attributes,
		          &entry_index,
		          (intptr_t *) attribute_record,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		attribute_record = NULL;

		result = libfshfs_file_entry_get_size(
		          file_entry,
		          &size,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Trigger libfshfs_internal_file_entry_get_data_stream via seek_offset
		 */
		offset = libfshfs_file_entry_seek_offset(
		          file_entry,
		          0,
		          SEEK_SET,
		          &error );

		if( compression_methods[ method_index ] == 99 )
		{
			FSHFS_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) -1 );

			libcerror_error_free(
			 &error );
		}
		else
		{
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		/* Test has_resource_fork and get_resource_fork on compressed entries (4, 8, 10, 12 return 0)
		 */
		result = libfshfs_file_entry_has_resource_fork(
		          file_entry,
		          &error );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = libfshfs_file_entry_get_resource_fork(
		          file_entry,
		          &resource_fork,
		          &error );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( resource_fork != NULL )
		{
			libfshfs_data_stream_free(
			 &resource_fork,
			 NULL );
		}
		result = libfshfs_file_entry_free(
		          &file_entry,
		          &error );

		FSHFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Clean up
	 */
	result = libfshfs_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_free(
	          &io_handle,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( resource_fork != NULL )
	{
		libfshfs_data_stream_free(
		 &resource_fork,
		 NULL );
	}
	if( attribute_record != NULL )
	{
		libfshfs_attribute_record_free(
		 &attribute_record,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_record != NULL )
	{
		libfshfs_file_record_free(
		 &file_record,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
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

/* Tests indirect nodes, traditional HFS records, and getter error paths
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_indirect_and_hfs_records(
     void )
{
	uint8_t file_record_data[ 248 ];
	uint8_t hfs_dir_data[ 70 ];
	uint8_t hfs_file_data[ 102 ];
	uint8_t buffer[ 16 ];
	uint8_t utf8_buffer[ 16 ];
	uint16_t utf16_buffer[ 16 ];
	uint8_t utf8_name[ 5 ]   = "test";
	uint16_t utf16_name[ 5 ] = { 't', 'e', 's', 't', 0 };

	libcerror_error_t *error                              = NULL;
	libfshfs_data_stream_t *resource_fork                 = NULL;
	libfshfs_directory_entry_t *directory_entry           = NULL;
	libfshfs_directory_entry_t *indirect_directory_entry  = NULL;
	libfshfs_directory_record_t *directory_record         = NULL;
	libfshfs_extended_attribute_t *extended_attribute     = NULL;
	libfshfs_file_entry_t *file_entry                     = NULL;
	libfshfs_file_entry_t *parent_file_entry              = NULL;
	libfshfs_file_entry_t *sub_file_entry                 = NULL;
	libfshfs_file_record_t *file_record                   = NULL;
	libfshfs_file_system_t *file_system                   = NULL;
	libfshfs_internal_file_entry_t *internal_file_entry   = NULL;
	libfshfs_io_handle_t *io_handle                       = NULL;
	void *memset_result                                   = NULL;
	off64_t extent_offset                                 = 0;
	off64_t offset                                        = 0;
	size64_t extent_size                                  = 0;
	size64_t size                                         = 0;
	size_t string_size                                    = 0;
	ssize_t read_count                                    = 0;
	int32_t posix_time                                    = 0;
	uint32_t extent_flags                                 = 0;
	uint32_t hfs_time                                     = 0;
	uint32_t major_device_number                          = 0;
	uint32_t minor_device_number                          = 0;
	uint32_t value_32bit                                  = 0;
	uint16_t file_mode                                    = 0;
	int number_of_attributes                              = 0;
	int number_of_extents                                 = 0;
	int number_of_sub_entries                             = 0;
	int result                                            = 0;

	/* Initialize test fixtures
	 */
	result = libfshfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS_PLUS;
	io_handle->block_size       = 4096;

	result = libfshfs_file_system_initialize(
	          &file_system,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Build a hard-link file record (type 'hlnk' + creator 'hfs+', link_reference = 100)
	 *    so libfshfs_internal_file_entry_get_directory_entry fails on every getter
	 */
	memset_result = memory_set(
	                 file_record_data,
	                 0,
	                 sizeof( file_record_data ) );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_record_data[ 1 ]  = 0x02;
	file_record_data[ 3 ]  = 0x20;
	file_record_data[ 11 ] = 50;
	file_record_data[ 42 ] = 0x81;
	file_record_data[ 43 ] = 0xa4;
	/* link_reference = 100 (offset 44..47)
	 */
	file_record_data[ 47 ] = 100;
	/* file_type = 'hlnk' (offset 48..51), file_creator = 'hfs+' (offset 52..55)
	 */
	file_record_data[ 48 ] = 'h';
	file_record_data[ 49 ] = 'l';
	file_record_data[ 50 ] = 'n';
	file_record_data[ 51 ] = 'k';
	file_record_data[ 52 ] = 'h';
	file_record_data[ 53 ] = 'f';
	file_record_data[ 54 ] = 's';
	file_record_data[ 55 ] = '+';

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          file_record_data,
	          sizeof( file_record_data ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_catalog_record(
	          directory_entry,
	          LIBFSHFS_RECORD_TYPE_HFSPLUS_FILE_RECORD,
	          (intptr_t *) file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_record = NULL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry = NULL;

	/* Verify link identifier and identifier swap for indirect node
	 */
	result = libfshfs_file_entry_get_link_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 50 );

	/* Exercise get_directory_entry failure across all getters
	 */
	result = libfshfs_file_entry_get_creation_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_modification_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_entry_modification_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_access_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_backup_time(
	          file_entry,
	          &hfs_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_added_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_links(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_owner_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_group_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_file_entry            = (libfshfs_internal_file_entry_t *) file_entry;
	internal_file_entry->file_mode = LIBFSHFS_FILE_TYPE_BLOCK_DEVICE | 0x0180;

	result = libfshfs_file_entry_get_device_identifier(
	          file_entry,
	          &value_32bit,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_file_entry->file_mode = LIBFSHFS_FILE_TYPE_SYMBOLIC_LINK | 0x01ff;

	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buffer,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buffer,
	          16,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_file_entry->file_mode = LIBFSHFS_FILE_TYPE_REGULAR_FILE | 0x01a4;

	result = libfshfs_file_entry_has_resource_fork(
	          file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          &resource_fork,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_entries,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          utf8_name,
	          4,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_name,
	          4,
	          &sub_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &number_of_attributes,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          utf8_name,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_name,
	          4,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          utf8_name,
	          4,
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_name,
	          4,
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer(
	              file_entry,
	              buffer,
	              16,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfshfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              16,
	              0,
	              &error );

	FSHFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfshfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
	          &number_of_extents,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Attach an indirect_node_directory_entry so libfshfs_file_entry_free frees it
	 */
	result = libfshfs_directory_entry_initialize(
	          &indirect_directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file_entry                                = (libfshfs_internal_file_entry_t *) file_entry;
	internal_file_entry->indirect_node_directory_entry = indirect_directory_entry;
	indirect_directory_entry                           = NULL;

	result = libfshfs_internal_file_entry_get_directory_entry(
	          internal_file_entry,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry = NULL;

	/* Test libfshfs_internal_file_entry_get_directory_entry error cases
	 */
	result = libfshfs_internal_file_entry_get_directory_entry(
	          NULL,
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_internal_file_entry_get_directory_entry(
	          internal_file_entry,
	          NULL,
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

	/* 2. Test traditional HFS directory record and file record in initialize
	 */
	io_handle->file_system_type = LIBFSHFS_FILE_SYSTEM_TYPE_HFS;

	memset_result = memory_set(
	                 hfs_dir_data,
	                 0,
	                 sizeof( hfs_dir_data ) );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	hfs_dir_data[ 0 ] = 0x01;
	hfs_dir_data[ 9 ] = 2;

	result = libfshfs_directory_record_initialize(
	          &directory_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_record_read_data(
	          directory_record,
	          hfs_dir_data,
	          sizeof( hfs_dir_data ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_catalog_record(
	          directory_entry,
	          LIBFSHFS_RECORD_TYPE_HFS_DIRECTORY_RECORD,
	          (intptr_t *) directory_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_record = NULL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry = NULL;

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 hfs_file_data,
	                 0,
	                 sizeof( hfs_file_data ) );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	hfs_file_data[ 0 ]  = 0x02;
	hfs_file_data[ 23 ] = 16;

	result = libfshfs_file_record_initialize(
	          &file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_record_read_data(
	          file_record,
	          hfs_file_data,
	          sizeof( hfs_file_data ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_directory_entry_set_catalog_record(
	          directory_entry,
	          LIBFSHFS_RECORD_TYPE_HFS_FILE_RECORD,
	          (intptr_t *) file_record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_record = NULL;

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          NULL,
	          file_system,
	          directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry = NULL;

	/* Test HFS device number calculation (non-HFS+)
	 */
	internal_file_entry            = (libfshfs_internal_file_entry_t *) file_entry;
	internal_file_entry->file_mode = LIBFSHFS_FILE_TYPE_CHARACTER_DEVICE | 0x0180;
	( (libfshfs_file_record_t *) internal_file_entry->directory_entry->catalog_record )->special_permissions = 0x0102UL;

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "major_device_number",
	 major_device_number,
	 (uint32_t) 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "minor_device_number",
	 minor_device_number,
	 (uint32_t) 2 );

	/* Test symlink with empty data fork (size == 0) and short read failure
	 */
	internal_file_entry->file_mode = LIBFSHFS_FILE_TYPE_SYMBOLIC_LINK | 0x01ff;

	result = libfshfs_internal_file_entry_get_symbolic_link_data(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_internal_file_entry_get_symbolic_link_data(
	          internal_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test symlink read failure with non-zero size and NULL file_io_handle
	 */
	if( internal_file_entry->data_stream != NULL )
	{
		libfdata_stream_free(
		 &( internal_file_entry->data_stream ),
		 NULL );
	}
	( (libfshfs_file_record_t *) internal_file_entry->directory_entry->catalog_record )->data_fork_descriptor->size = 16;

	result = libfshfs_internal_file_entry_get_symbolic_link_data(
	          internal_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY )
	/* Test symlink allocation failure
	 */
	if( internal_file_entry->data_stream != NULL )
	{
		libfdata_stream_free(
		 &( internal_file_entry->data_stream ),
		 NULL );
	}
	fshfs_test_malloc_attempts_before_fail = 4;

	result = libfshfs_internal_file_entry_get_symbolic_link_data(
	          internal_file_entry,
	          &error );

	if( fshfs_test_malloc_attempts_before_fail != -1 )
	{
		fshfs_test_malloc_attempts_before_fail = -1;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

	result = libfshfs_file_entry_free(
	          &file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = libfshfs_file_system_free(
	          &file_system,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_io_handle_free(
	          &io_handle,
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
	if( resource_fork != NULL )
	{
		libfshfs_data_stream_free(
		 &resource_fork,
		 NULL );
	}
	if( extended_attribute != NULL )
	{
		libfshfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( parent_file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &parent_file_entry,
		 NULL );
	}
	if( sub_file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfshfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( indirect_directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &indirect_directory_entry,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( directory_record != NULL )
	{
		libfshfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	if( file_record != NULL )
	{
		libfshfs_file_record_free(
		 &file_record,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfshfs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfshfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* The operations used to test failing functions
 */
enum FSHFS_TEST_FILE_ENTRY_OPERATIONS
{
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_IDENTIFIER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_PARENT_IDENTIFIER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_LINK_IDENTIFIER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_CREATION_TIME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_MODIFICATION_TIME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ENTRY_MODIFICATION_TIME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ACCESS_TIME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_BACKUP_TIME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_LINKS,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_OWNER_IDENTIFIER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_GROUP_IDENTIFIER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_DEVICE_IDENTIFIER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ADDED_TIME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_FILE_MODE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_DEVICE_NUMBER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_PARENT_FILE_ENTRY,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_SYMBOLIC_LINK_TARGET_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_SYMBOLIC_LINK_TARGET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_NAME_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_SYMBOLIC_LINK_TARGET_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_SYMBOLIC_LINK_TARGET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_RESOURCE_FORK,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_RESOURCE_FORK,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENDED_ATTRIBUTES,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_INDEX,
	FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_EXTENDED_ATTRIBUTE_BY_UTF8_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_EXTENDED_ATTRIBUTE_BY_UTF16_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_UTF8_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_UTF16_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_INDEX,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_UTF8_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_UTF16_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER_AT_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_SEEK_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENTS,
	FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENT_BY_INDEX,
	FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_READ_BUFFER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_READ_BUFFER_AT_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_SEEK_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_NUMBER_OF_EXTENTS,
	FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_EXTENT_BY_INDEX,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF8_NAME_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF8_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF16_NAME_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF16_NAME,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_READ_BUFFER,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_READ_BUFFER_AT_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_SEEK_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_OFFSET,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_SIZE,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_NUMBER_OF_EXTENTS,
	FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_EXTENT_BY_INDEX,
	FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY,
	FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_DATA_STREAM,
	FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_EXTENDED_ATTRIBUTE
};

typedef struct fshfs_test_file_entry_context fshfs_test_file_entry_context_t;

struct fshfs_test_file_entry_context
{
	/* The file IO handle
	 */
	libbfio_handle_t *file_io_handle;

	/* The volume
	 */
	libfshfs_volume_t *volume;

	/* The file entry
	 */
	libfshfs_file_entry_t *file_entry;

	/* The resource fork data stream
	 */
	libfshfs_data_stream_t *data_stream;

	/* The extended attribute
	 */
	libfshfs_extended_attribute_t *extended_attribute;

	/* The file entry returned by an operation
	 */
	libfshfs_file_entry_t *other_file_entry;
};

typedef struct fshfs_test_file_entry_operation_values fshfs_test_file_entry_operation_values_t;

struct fshfs_test_file_entry_operation_values
{
	/* The path of the file entry
	 */
	const char *path;

	/* The operation
	 */
	int operation;

	/* The expected result if no function fails
	 */
	int expected_result;

	/* The expected value if no function fails
	 */
	uint64_t expected_value;
};

/* Closes a test context
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_file_entry_context_close(
            fshfs_test_file_entry_context_t *context )
{
	int result = 1;

	if( context->other_file_entry != NULL )
	{
		if( libfshfs_file_entry_free(
		     &( context->other_file_entry ),
		     NULL ) != 1 )
		{
			result = -1;
		}
	}
	if( context->data_stream != NULL )
	{
		if( libfshfs_data_stream_free(
		     &( context->data_stream ),
		     NULL ) != 1 )
		{
			result = -1;
		}
	}
	if( context->extended_attribute != NULL )
	{
		if( libfshfs_extended_attribute_free(
		     &( context->extended_attribute ),
		     NULL ) != 1 )
		{
			result = -1;
		}
	}
	if( context->file_entry != NULL )
	{
		if( libfshfs_file_entry_free(
		     &( context->file_entry ),
		     NULL ) != 1 )
		{
			result = -1;
		}
	}
	if( context->volume != NULL )
	{
		if( libfshfs_volume_free(
		     &( context->volume ),
		     NULL ) != 1 )
		{
			result = -1;
		}
	}
	if( context->file_io_handle != NULL )
	{
		if( fshfs_test_close_file_io_handle(
		     &( context->file_io_handle ),
		     NULL ) != 0 )
		{
			result = -1;
		}
	}
	return( result );
}

/* Opens a test context and prepares the values needed by the operation
 * Returns 1 if successful or -1 on error
 */
static int fshfs_test_file_entry_context_open(
            fshfs_test_file_entry_context_t *context,
            uint8_t *image,
            const fshfs_test_file_entry_operation_values_t *operation_values,
            libcerror_error_t **error )
{
	const char *attribute_name = NULL;
	size64_t size              = 0;
	size_t string_size         = 0;
	int number_of_values       = 0;

	if( fshfs_test_open_file_io_handle(
	     &( context->file_io_handle ),
	     image,
	     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libfshfs_volume_initialize(
	     &( context->volume ),
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libfshfs_volume_open_file_io_handle(
	     context->volume,
	     context->file_io_handle,
	     LIBFSHFS_OPEN_READ,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libfshfs_volume_get_file_entry_by_utf8_path(
	     context->volume,
	     (uint8_t *) operation_values->path,
	     narrow_string_length(
	      operation_values->path ),
	     &( context->file_entry ),
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ( operation_values->operation >= FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_READ_BUFFER )
	 && ( operation_values->operation <= FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_EXTENT_BY_INDEX ) )
	{
		if( libfshfs_file_entry_get_resource_fork(
		     context->file_entry,
		     &( context->data_stream ),
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	else if( operation_values->operation == FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY )
	{
		/* Populate the values that are cached by the file entry, some of which
		 * do not apply to the type of the file entry
		 */
		libfshfs_file_entry_get_size(
		 context->file_entry,
		 &size,
		 NULL );

		libfshfs_file_entry_get_number_of_extents(
		 context->file_entry,
		 &number_of_values,
		 NULL );

		libfshfs_file_entry_get_number_of_extended_attributes(
		 context->file_entry,
		 &number_of_values,
		 NULL );

		libfshfs_file_entry_get_number_of_sub_file_entries(
		 context->file_entry,
		 &number_of_values,
		 NULL );

		libfshfs_file_entry_get_utf8_symbolic_link_target_size(
		 context->file_entry,
		 &string_size,
		 NULL );

		libfshfs_file_entry_seek_offset(
		 context->file_entry,
		 0,
		 SEEK_SET,
		 NULL );
	}
	else if( operation_values->operation == FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_DATA_STREAM )
	{
		if( libfshfs_file_entry_get_resource_fork(
		     context->file_entry,
		     &( context->data_stream ),
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	else if( operation_values->operation >= FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF8_NAME_SIZE )
	{
		/* Inline data has no extents, so use it to test the extent functions
		 */
		if( ( operation_values->operation == FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_NUMBER_OF_EXTENTS )
		 || ( operation_values->operation == FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_EXTENT_BY_INDEX ) )
		{
			attribute_name = "user.inline";
		}
		else
		{
			attribute_name = "user.fork";
		}
		if( libfshfs_file_entry_get_extended_attribute_by_utf8_name(
		     context->file_entry,
		     (uint8_t *) attribute_name,
		     narrow_string_length(
		      attribute_name ),
		     &( context->extended_attribute ),
		     error ) != 1 )
		{
			return( -1 );
		}
		if( operation_values->operation == FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_EXTENDED_ATTRIBUTE )
		{
			/* Create the data stream of the extended attribute
			 */
			if( libfshfs_extended_attribute_seek_offset(
			     context->extended_attribute,
			     0,
			     SEEK_SET,
			     error ) == -1 )
			{
				return( -1 );
			}
		}
	}
	return( 1 );
}

/* Runs a single operation
 * Returns the result of the operation or -2 if an object was returned on error
 */
static int fshfs_test_file_entry_run_operation(
            fshfs_test_file_entry_context_t *context,
            int operation,
            uint64_t *value,
            libcerror_error_t **error )
{
	uint16_t utf16_attribute_name[ 11 ] = { 'u', 's', 'e', 'r', '.', 'i', 'n', 'l', 'i', 'n', 'e' };
	uint16_t utf16_file_name[ 10 ]      = { 'n', 'e', 's', 't', 'e', 'd', '.', 't', 'x', 't' };
	uint16_t utf16_string[ 64 ]         = { 0 };
	uint8_t utf8_string[ 64 ]           = { 0 };
	uint8_t buffer[ 16 ]                = { 0 };
	size64_t size                       = 0;
	size_t string_size                  = 0;
	ssize_t read_count                  = 0;
	off64_t offset                      = 0;
	int32_t value_signed_32bit          = 0;
	uint32_t minor_number               = 0;
	uint32_t value_32bit                = 0;
	uint16_t value_16bit                = 0;
	int result                          = 0;
	int value_int                       = 0;

	*value = 0;

	switch( operation )
	{
		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_IDENTIFIER:
			result = libfshfs_file_entry_get_identifier(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_PARENT_IDENTIFIER:
			result = libfshfs_file_entry_get_parent_identifier(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_LINK_IDENTIFIER:
			result = libfshfs_file_entry_get_link_identifier(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_CREATION_TIME:
			result = libfshfs_file_entry_get_creation_time(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_MODIFICATION_TIME:
			result = libfshfs_file_entry_get_modification_time(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ENTRY_MODIFICATION_TIME:
			result = libfshfs_file_entry_get_entry_modification_time(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ACCESS_TIME:
			result = libfshfs_file_entry_get_access_time(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_BACKUP_TIME:
			result = libfshfs_file_entry_get_backup_time(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_LINKS:
			result = libfshfs_file_entry_get_number_of_links(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_OWNER_IDENTIFIER:
			result = libfshfs_file_entry_get_owner_identifier(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_GROUP_IDENTIFIER:
			result = libfshfs_file_entry_get_group_identifier(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_DEVICE_IDENTIFIER:
			result = libfshfs_file_entry_get_device_identifier(
			          context->file_entry,
			          &value_32bit,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ADDED_TIME:
			result = libfshfs_file_entry_get_added_time(
			          context->file_entry,
			          &value_signed_32bit,
			          error );

			*value = (uint64_t) value_signed_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_FILE_MODE:
			result = libfshfs_file_entry_get_file_mode(
			          context->file_entry,
			          &value_16bit,
			          error );

			*value = value_16bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_DEVICE_NUMBER:
			result = libfshfs_file_entry_get_device_number(
			          context->file_entry,
			          &value_32bit,
			          &minor_number,
			          error );

			*value = value_32bit;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_PARENT_FILE_ENTRY:
			result = libfshfs_file_entry_get_parent_file_entry(
			          context->file_entry,
			          &( context->other_file_entry ),
			          error );

			if( context->other_file_entry != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME_SIZE:
			result = libfshfs_file_entry_get_utf8_name_size(
			          context->file_entry,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME:
			result = libfshfs_file_entry_get_utf8_name(
			          context->file_entry,
			          utf8_string,
			          64,
			          error );

			*value = utf8_string[ 0 ];
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_SYMBOLIC_LINK_TARGET_SIZE:
			result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
			          context->file_entry,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_SYMBOLIC_LINK_TARGET:
			result = libfshfs_file_entry_get_utf8_symbolic_link_target(
			          context->file_entry,
			          utf8_string,
			          64,
			          error );

			*value = utf8_string[ 0 ];
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_NAME_SIZE:
			result = libfshfs_file_entry_get_utf16_name_size(
			          context->file_entry,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_NAME:
			result = libfshfs_file_entry_get_utf16_name(
			          context->file_entry,
			          utf16_string,
			          64,
			          error );

			*value = utf16_string[ 0 ];
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_SYMBOLIC_LINK_TARGET_SIZE:
			result = libfshfs_file_entry_get_utf16_symbolic_link_target_size(
			          context->file_entry,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_SYMBOLIC_LINK_TARGET:
			result = libfshfs_file_entry_get_utf16_symbolic_link_target(
			          context->file_entry,
			          utf16_string,
			          64,
			          error );

			*value = utf16_string[ 0 ];
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_RESOURCE_FORK:
			result = libfshfs_file_entry_has_resource_fork(
			          context->file_entry,
			          error );

			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_RESOURCE_FORK:
			result = libfshfs_file_entry_get_resource_fork(
			          context->file_entry,
			          &( context->data_stream ),
			          error );

			if( context->data_stream != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENDED_ATTRIBUTES:
			result = libfshfs_file_entry_get_number_of_extended_attributes(
			          context->file_entry,
			          &value_int,
			          error );

			*value = (uint64_t) value_int;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_INDEX:
			result = libfshfs_file_entry_get_extended_attribute_by_index(
			          context->file_entry,
			          0,
			          &( context->extended_attribute ),
			          error );

			if( context->extended_attribute != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_EXTENDED_ATTRIBUTE_BY_UTF8_NAME:
			result = libfshfs_file_entry_has_extended_attribute_by_utf8_name(
			          context->file_entry,
			          (uint8_t *) "user.inline",
			          11,
			          error );

			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_EXTENDED_ATTRIBUTE_BY_UTF16_NAME:
			result = libfshfs_file_entry_has_extended_attribute_by_utf16_name(
			          context->file_entry,
			          utf16_attribute_name,
			          11,
			          error );

			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_UTF8_NAME:
			result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
			          context->file_entry,
			          (uint8_t *) "user.inline",
			          11,
			          &( context->extended_attribute ),
			          error );

			if( context->extended_attribute != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_UTF16_NAME:
			result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
			          context->file_entry,
			          utf16_attribute_name,
			          11,
			          &( context->extended_attribute ),
			          error );

			if( context->extended_attribute != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES:
			result = libfshfs_file_entry_get_number_of_sub_file_entries(
			          context->file_entry,
			          &value_int,
			          error );

			*value = (uint64_t) value_int;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_INDEX:
			result = libfshfs_file_entry_get_sub_file_entry_by_index(
			          context->file_entry,
			          0,
			          &( context->other_file_entry ),
			          error );

			if( context->other_file_entry != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_UTF8_NAME:
			result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
			          context->file_entry,
			          (uint8_t *) "nested.txt",
			          10,
			          &( context->other_file_entry ),
			          error );

			if( context->other_file_entry != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_UTF16_NAME:
			result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
			          context->file_entry,
			          utf16_file_name,
			          10,
			          &( context->other_file_entry ),
			          error );

			if( context->other_file_entry != NULL )
			{
				/* An object must not be returned on error
				 */
				if( result != 1 )
				{
					result = -2;
				}
				*value = 1;
			}
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER:
			read_count = libfshfs_file_entry_read_buffer(
			              context->file_entry,
			              buffer,
			              16,
			              error );

			*value = buffer[ 0 ];

			result = ( read_count < 0 ) ? -1 : (int) read_count;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER_AT_OFFSET:
			read_count = libfshfs_file_entry_read_buffer_at_offset(
			              context->file_entry,
			              buffer,
			              16,
			              1,
			              error );

			*value = buffer[ 0 ];

			result = ( read_count < 0 ) ? -1 : (int) read_count;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_SEEK_OFFSET:
			offset = libfshfs_file_entry_seek_offset(
			              context->file_entry,
			              2,
			              SEEK_SET,
			              error );

			*value = (uint64_t) offset;

			result = ( offset == -1 ) ? -1 : 1;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_OFFSET:
			result = libfshfs_file_entry_get_offset(
			          context->file_entry,
			          &offset,
			          error );

			*value = (uint64_t) offset;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SIZE:
			result = libfshfs_file_entry_get_size(
			          context->file_entry,
			          &size,
			          error );

			*value = (uint64_t) size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENTS:
			result = libfshfs_file_entry_get_number_of_extents(
			          context->file_entry,
			          &value_int,
			          error );

			*value = (uint64_t) value_int;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENT_BY_INDEX:
			result = libfshfs_file_entry_get_extent_by_index(
			          context->file_entry,
			          0,
			          &offset,
			          &size,
			          &value_32bit,
			          error );

			*value = (uint64_t) offset;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_READ_BUFFER:
			read_count = libfshfs_data_stream_read_buffer(
			              context->data_stream,
			              buffer,
			              16,
			              error );

			*value = buffer[ 0 ];

			result = ( read_count < 0 ) ? -1 : (int) read_count;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_READ_BUFFER_AT_OFFSET:
			read_count = libfshfs_data_stream_read_buffer_at_offset(
			              context->data_stream,
			              buffer,
			              16,
			              1,
			              error );

			*value = buffer[ 0 ];

			result = ( read_count < 0 ) ? -1 : (int) read_count;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_SEEK_OFFSET:
			offset = libfshfs_data_stream_seek_offset(
			              context->data_stream,
			              2,
			              SEEK_SET,
			              error );

			*value = (uint64_t) offset;

			result = ( offset == -1 ) ? -1 : 1;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_OFFSET:
			result = libfshfs_data_stream_get_offset(
			          context->data_stream,
			          &offset,
			          error );

			*value = (uint64_t) offset;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_SIZE:
			result = libfshfs_data_stream_get_size(
			          context->data_stream,
			          &size,
			          error );

			*value = (uint64_t) size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_NUMBER_OF_EXTENTS:
			result = libfshfs_data_stream_get_number_of_extents(
			          context->data_stream,
			          &value_int,
			          error );

			*value = (uint64_t) value_int;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_EXTENT_BY_INDEX:
			result = libfshfs_data_stream_get_extent_by_index(
			          context->data_stream,
			          0,
			          &offset,
			          &size,
			          &value_32bit,
			          error );

			*value = (uint64_t) offset;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF8_NAME_SIZE:
			result = libfshfs_extended_attribute_get_utf8_name_size(
			          context->extended_attribute,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF8_NAME:
			result = libfshfs_extended_attribute_get_utf8_name(
			          context->extended_attribute,
			          utf8_string,
			          64,
			          error );

			*value = utf8_string[ 0 ];
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF16_NAME_SIZE:
			result = libfshfs_extended_attribute_get_utf16_name_size(
			          context->extended_attribute,
			          &string_size,
			          error );

			*value = (uint64_t) string_size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF16_NAME:
			result = libfshfs_extended_attribute_get_utf16_name(
			          context->extended_attribute,
			          utf16_string,
			          64,
			          error );

			*value = utf16_string[ 0 ];
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_READ_BUFFER:
			read_count = libfshfs_extended_attribute_read_buffer(
			              context->extended_attribute,
			              buffer,
			              16,
			              error );

			*value = buffer[ 0 ];

			result = ( read_count < 0 ) ? -1 : (int) read_count;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_READ_BUFFER_AT_OFFSET:
			read_count = libfshfs_extended_attribute_read_buffer_at_offset(
			              context->extended_attribute,
			              buffer,
			              16,
			              1,
			              error );

			*value = buffer[ 0 ];

			result = ( read_count < 0 ) ? -1 : (int) read_count;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_SEEK_OFFSET:
			offset = libfshfs_extended_attribute_seek_offset(
			              context->extended_attribute,
			              2,
			              SEEK_SET,
			              error );

			*value = (uint64_t) offset;

			result = ( offset == -1 ) ? -1 : 1;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_OFFSET:
			result = libfshfs_extended_attribute_get_offset(
			          context->extended_attribute,
			          &offset,
			          error );

			*value = (uint64_t) offset;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_SIZE:
			result = libfshfs_extended_attribute_get_size(
			          context->extended_attribute,
			          &size,
			          error );

			*value = (uint64_t) size;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_NUMBER_OF_EXTENTS:
			result = libfshfs_extended_attribute_get_number_of_extents(
			          context->extended_attribute,
			          &value_int,
			          error );

			*value = (uint64_t) value_int;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_EXTENT_BY_INDEX:
			result = libfshfs_extended_attribute_get_extent_by_index(
			          context->extended_attribute,
			          0,
			          &offset,
			          &size,
			          &value_32bit,
			          error );

			*value = (uint64_t) offset;
			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY:
			result = libfshfs_file_entry_free(
			          &( context->file_entry ),
			          error );

			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_DATA_STREAM:
			result = libfshfs_data_stream_free(
			          &( context->data_stream ),
			          error );

			break;

		case FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_EXTENDED_ATTRIBUTE:
			result = libfshfs_extended_attribute_free(
			          &( context->extended_attribute ),
			          error );

			break;

		default:
			result = -2;

			break;
	}
	return( result );
}

/* Runs operations without and with each of the functions they depend on failing
 * Returns 1 if successful or 0 if not
 */
static int fshfs_test_file_entry_run_failing_operations(
            uint8_t *image,
            const fshfs_test_file_entry_operation_values_t *operation_values,
            int number_of_operations )
{
	char backtrace[ 2048 ];

	fshfs_test_file_entry_context_t context;

	int *fault_counters[ 9 ];

	libcerror_error_t *error = NULL;
	void *memset_result      = NULL;
	uint64_t value           = 0;
	int attempt              = 0;
	int fault_index          = 0;
	int fault_was_used       = 0;
	int number_of_faults     = 0;
	int operation_index      = 0;
	int result               = 0;

	memset_result = memory_set(
	                 &context,
	                 0,
	                 sizeof( fshfs_test_file_entry_context_t ) );

	if( memset_result == NULL )
	{
		return( 0 );
	}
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
				result = fshfs_test_file_entry_context_open(
				          &context,
				          image,
				          &( operation_values[ operation_index ] ),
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
				result = fshfs_test_file_entry_run_operation(
				          &context,
				          operation_values[ operation_index ].operation,
				          &value,
				          &error );

				if( fault_index >= 0 )
				{
					fault_was_used = ( *( fault_counters[ fault_index ] ) == -1 );

					*( fault_counters[ fault_index ] ) = -1;
				}
#if defined( HAVE_FSHFS_TEST_RWLOCK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
				/* The lock is released after the object has been created
				 */
				if( ( result == -2 )
				 && ( fault_was_used != 0 )
				 && ( fault_counters[ fault_index ] == &fshfs_test_pthread_rwlock_unlock_attempts_before_fail ) )
				{
					result = -1;
				}
#endif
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
					 operation_values[ operation_index ].expected_result );

					FSHFS_TEST_ASSERT_EQUAL_UINT64(
					 "value",
					 value,
					 operation_values[ operation_index ].expected_value );

					if( operation_values[ operation_index ].expected_result == -1 )
					{
						FSHFS_TEST_ASSERT_IS_NOT_NULL(
						 "error",
						 error );

						libcerror_error_free(
						 &error );
					}
					else
					{
						FSHFS_TEST_ASSERT_IS_NULL(
						 "error",
						 error );
					}
				}
				result = fshfs_test_file_entry_context_close(
				          &context );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				attempt++;
			}
			while( fault_was_used != 0 );
		}
	}
	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "path: %s operation: %d fault: %d attempt: %d\n",
	 operation_values[ operation_index ].path,
	 operation_values[ operation_index ].operation,
	 fault_index,
	 attempt );

	if( error != NULL )
	{
		FSHFS_TEST_FPRINT_ERROR( error )

		libcerror_error_free(
		 &error );
	}
	fshfs_test_file_entry_context_close(
	 &context );

	return( 0 );
}

/* Tests file entry functions while functions they depend on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_failing_functions(
     void )
{
	fshfs_test_file_entry_operation_values_t operation_values[] = {
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_IDENTIFIER, 1, 16 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_PARENT_IDENTIFIER, 1, 2 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_LINK_IDENTIFIER, 0, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_CREATION_TIME, 1, 0xd0000011UL },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_MODIFICATION_TIME, 1, 0xd0000012UL },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ENTRY_MODIFICATION_TIME, 1, 0xd0000013UL },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ACCESS_TIME, 1, 0xd0000014UL },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_BACKUP_TIME, 1, 0xd0000015UL },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_LINKS, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_OWNER_IDENTIFIER, 1, 501 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_GROUP_IDENTIFIER, 1, 20 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_DEVICE_IDENTIFIER, 0, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_ADDED_TIME, 1, 0x50000002UL },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_FILE_MODE, 1, 0x81a4 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_DEVICE_NUMBER, 0, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_PARENT_FILE_ENTRY, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME_SIZE, 1, 10 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME, 1, 'h' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_NAME_SIZE, 1, 10 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_NAME, 1, 'h' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_RESOURCE_FORK, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_RESOURCE_FORK, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENDED_ATTRIBUTES, 1, 2 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_INDEX, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_EXTENDED_ATTRIBUTE_BY_UTF8_NAME, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_EXTENDED_ATTRIBUTE_BY_UTF16_NAME, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_UTF8_NAME, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_UTF16_NAME, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER, 16, 'H' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER_AT_OFFSET, 16, 'e' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_SEEK_OFFSET, 1, 2 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_OFFSET, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SIZE, 1, 4111 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENTS, 1, 2 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENT_BY_INDEX, 1, 11 * 4096 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_READ_BUFFER, 13, 'R' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_READ_BUFFER_AT_OFFSET, 12, 'e' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_SEEK_OFFSET, 1, 2 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_OFFSET, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_SIZE, 1, 13 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_NUMBER_OF_EXTENTS, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_DATA_STREAM_GET_EXTENT_BY_INDEX, 1, 14 * 4096 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF8_NAME_SIZE, 1, 10 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF8_NAME, 1, 'u' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF16_NAME_SIZE, 1, 10 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_UTF16_NAME, 1, 'u' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_READ_BUFFER, 13, 'R' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_READ_BUFFER_AT_OFFSET, 12, 'e' },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_SEEK_OFFSET, 1, 2 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_OFFSET, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_SIZE, 1, 13 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_NUMBER_OF_EXTENTS, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_EXTENDED_ATTRIBUTE_GET_EXTENT_BY_INDEX, -1, 0 },
		{ "/link.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_SYMBOLIC_LINK_TARGET_SIZE, 1, 11 },
		{ "/link.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_SYMBOLIC_LINK_TARGET, 1, '/' },
		{ "/link.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_SYMBOLIC_LINK_TARGET_SIZE, 1, 11 },
		{ "/link.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF16_SYMBOLIC_LINK_TARGET, 1, '/' },
		{ "/link.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SIZE, 1, 10 },
		{ "/link.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_FILE_MODE, 1, 0xa1ff },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SIZE, 1, 11 },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER, 11, 'C' },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_READ_BUFFER_AT_OFFSET, 10, 'o' },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_SEEK_OFFSET, 1, 2 },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENDED_ATTRIBUTES, 1, 1 },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_HAS_RESOURCE_FORK, 0, 0 },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_EXTENDED_ATTRIBUTE_BY_INDEX, 1, 1 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 1, 1 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_INDEX, 1, 1 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_UTF8_NAME, 1, 1 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_UTF16_NAME, 1, 1 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_PARENT_FILE_ENTRY, 1, 1 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_EXTENDED_ATTRIBUTES, 1, 0 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME, 1, 's' },
		{ "/", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 1, 4 },
		{ "/", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SUB_FILE_ENTRY_BY_INDEX, 1, 1 },
		{ "/", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_UTF8_NAME_SIZE, 1, 8 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY, 1, 0 },
		{ "/link.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY, 1, 0 },
		{ "/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY, 1, 0 },
		{ "/subdir", FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_DATA_STREAM, 1, 0 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_EXTENDED_ATTRIBUTE, 1, 0 }
	};
	uint8_t *image = NULL;
	int result     = 0;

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

	result = fshfs_test_file_entry_run_failing_operations(
	          image,
	          operation_values,
	          (int) ( sizeof( operation_values ) / sizeof( fshfs_test_file_entry_operation_values_t ) ) );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Tests a file entry with compressed data in the resource fork while functions it depends on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_failing_functions_compressed_resource_fork(
     void )
{
	fshfs_test_file_entry_operation_values_t operation_values = {
		"/zfile.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_SEEK_OFFSET, 1, 2 };

	uint8_t *fork_data  = NULL;
	uint8_t *image      = NULL;
	size_t image_offset = 0;
	int result          = 0;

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

	/* Change the compression method in the attributes leaf node, block 10, to 4 (DEFLATE in resource fork)
	 */
	for( image_offset = 10 * 4096;
	     image_offset < ( ( 11 * 4096 ) - 8 );
	     image_offset++ )
	{
		if( memory_compare(
		     &( image[ image_offset ] ),
		     "fpmc",
		     4 ) == 0 )
		{
			image[ image_offset + 4 ] = 4;

			break;
		}
	}
	/* Add a resource fork of 1 block at block 14
	 */
	image_offset = fshfs_test_data_get_catalog_record_data_offset(
	                image,
	                FSHFS_TEST_DATA_ZFILE_TXT_RECORD_INDEX );

	fork_data = &( image[ image_offset + 168 ] );

	fork_data[ 6 ]  = 0x01;
	fork_data[ 15 ] = 1;
	fork_data[ 19 ] = 14;
	fork_data[ 23 ] = 1;

	result = fshfs_test_file_entry_run_failing_operations(
	          image,
	          &operation_values,
	          1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Tests file entry and extended attribute functions with invalid internal values
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_internal_error_cases(
     void )
{
	fshfs_test_file_entry_operation_values_t operation_values = {
		"/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_IDENTIFIER, 0, 0 };

	fshfs_test_file_entry_context_t context;
	libfshfs_file_system_t file_system_value;
	libfshfs_io_handle_t io_handle_value;

	uint16_t utf16_name[ 11 ]                                           = { 'u', 's', 'e', 'r', '.', 'i', 'n', 'l', 'i', 'n', 'e' };
	uint16_t invalid_utf16_name[ 1 ]                                    = { 0xd800 };
	uint8_t invalid_utf8_name[ 2 ]                                      = { 0xc0, 0x00 };

	libcerror_error_t *error                                            = NULL;
	libfdata_stream_t *fdata_stream                                     = NULL;
	libfshfs_attribute_record_t *attribute_record                       = NULL;
	libfshfs_attribute_record_t *compressed_data_attribute_record       = NULL;
	libfshfs_data_stream_t *data_stream                                 = NULL;
	libfshfs_directory_entry_t *directory_entry                         = NULL;
	libfshfs_extended_attribute_t *extended_attribute                   = NULL;
	libfshfs_extent_t *attribute_extent                                 = NULL;
	libfshfs_extent_t *extent                                           = NULL;
	libfshfs_file_entry_t *sub_file_entry                               = NULL;
	libfshfs_file_entry_t *file_entry                                   = NULL;
	libfshfs_fork_descriptor_t *fork_descriptor                         = NULL;
	libfshfs_internal_extended_attribute_t *internal_extended_attribute = NULL;
	libfshfs_internal_file_entry_t *internal_file_entry                 = NULL;
	uint8_t *image                                                      = NULL;
	size64_t extent_size                                                = 0;
	size64_t size                                                       = 0;
	size_t image_offset                                                 = 0;
	size_t string_size                                                  = 0;
	off64_t extent_offset                                               = 0;
	uint32_t block_number                                               = 0;
	uint32_t block_size                                                 = 0;
	uint32_t extent_flags                                               = 0;
	uint32_t major_number                                               = 0;
	uint32_t minor_number                                               = 0;
	uint16_t file_mode                                                  = 0;
	uint16_t record_type                                                = 0;
	int entry_index                                                     = 0;
	int result                                                          = 0;
	int value_int                                                       = 0;
	void *memset_result                                                 = NULL;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 &context,
	                 0,
	                 sizeof( fshfs_test_file_entry_context_t ) );

	if( memset_result == NULL )
	{
		return( 0 );
	}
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

	result = fshfs_test_file_entry_context_open(
	          &context,
	          image,
	          &operation_values,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = context.file_entry;

	/* Test functions with an output value that is already set, which is not dereferenced
	 */
	extended_attribute = (libfshfs_extended_attribute_t *) 0x12345678UL;
	sub_file_entry     = (libfshfs_file_entry_t *) 0x12345678UL;

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "user.inline",
	          11,
	          &extended_attribute,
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

	result = libfshfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_name,
	          11,
	          &extended_attribute,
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

	result = libfshfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (uint8_t *) "a",
	          1,
	          &sub_file_entry,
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

	result = libfshfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_name,
	          11,
	          &sub_file_entry,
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

	extended_attribute = NULL;

	internal_file_entry = (libfshfs_internal_file_entry_t *) file_entry;

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test functions with a directory entry that has an unsupported record type
	 */
	record_type = internal_file_entry->directory_entry->record_type;

	internal_file_entry->directory_entry->record_type = 0;

	result = libfshfs_file_entry_has_resource_fork(
	          file_entry,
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

	result = libfshfs_file_entry_get_resource_fork(
	          file_entry,
	          &data_stream,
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
	 "data_stream",
	 data_stream );

	/* Only a device has a device number
	 */
	file_mode                      = internal_file_entry->file_mode;
	internal_file_entry->file_mode = 0x2000;

	result = libfshfs_file_entry_get_device_number(
	          file_entry,
	          &major_number,
	          &minor_number,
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

	internal_file_entry->file_mode = file_mode;

	internal_file_entry->data_size = (size64_t) -1;

	result = libfshfs_internal_file_entry_get_data_size(
	          internal_file_entry,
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

	internal_file_entry->directory_entry->record_type = record_type;

	/* Test names that are not valid Unicode
	 */
	result = libfshfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          invalid_utf8_name,
	          2,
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

	result = libfshfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          invalid_utf16_name,
	          1,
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

	/* Test internal functions with invalid arguments
	 */
	result = libfshfs_internal_file_entry_get_data_stream_from_fork_descriptor(
	          NULL,
	          LIBFSHFS_FORK_TYPE_DATA,
	          &fdata_stream,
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

	result = libfshfs_internal_file_entry_get_attribute_record_by_utf8_name(
	          NULL,
	          (uint8_t *) "user.inline",
	          11,
	          &attribute_record,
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

	result = libfshfs_internal_file_entry_get_attribute_record_by_utf16_name(
	          NULL,
	          utf16_name,
	          11,
	          &attribute_record,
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

	result = libfshfs_internal_file_entry_get_data_stream_from_fork_descriptor(
	          internal_file_entry,
	          0x7f,
	          &fdata_stream,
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

	/* Test seek with an unsupported whence value
	 */
	result = (int) libfshfs_file_entry_seek_offset(
	                file_entry,
	                0,
	                88,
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

	/* Test values that are already set
	 */
	result = libfshfs_internal_file_entry_get_data_stream(
	          internal_file_entry,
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

	/* Test an extent of which the offset does not fit in 63 bits
	 */
	result = libfshfs_file_entry_get_number_of_extents(
	          file_entry,
	          &value_int,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          internal_file_entry->extents_array,
	          0,
	          (intptr_t **) &extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	block_size   = internal_file_entry->io_handle->block_size;
	block_number = extent->block_number;

	internal_file_entry->io_handle->block_size = 0xffffffffUL;
	extent->block_number                       = 0xffffffffUL;

	result = libfshfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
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

	internal_file_entry->io_handle->block_size = block_size;
	extent->block_number                       = block_number;

	result = fshfs_test_file_entry_context_close(
	          &context );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = NULL;

	operation_values.path = "/link.txt";

	result = fshfs_test_file_entry_context_open(
	          &context,
	          image,
	          &operation_values,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = context.file_entry;

	internal_file_entry = (libfshfs_internal_file_entry_t *) file_entry;

	/* Test a symbolic link of which the data fork cannot be retrieved
	 */
	internal_file_entry->directory_entry->record_type = 0;

	result = libfshfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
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

	internal_file_entry->directory_entry->record_type = record_type;

	result = libfshfs_internal_file_entry_get_symbolic_link_data(
	          internal_file_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_internal_file_entry_get_symbolic_link_data(
	          internal_file_entry,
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

	result = fshfs_test_file_entry_context_close(
	          &context );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = NULL;

	operation_values.path = "/zfile.txt";

	result = fshfs_test_file_entry_context_open(
	          &context,
	          image,
	          &operation_values,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = context.file_entry;

	internal_file_entry = (libfshfs_internal_file_entry_t *) file_entry;

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test determining the data size again
	 */
	result = libfshfs_internal_file_entry_get_data_size(
	          internal_file_entry,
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

	compressed_data_attribute_record = internal_file_entry->compressed_data_attribute_record;

	internal_file_entry->compressed_data_attribute_record = NULL;

	result = libfshfs_internal_file_entry_get_data_size(
	          internal_file_entry,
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

	internal_file_entry->compressed_data_attribute_record = compressed_data_attribute_record;
	compressed_data_attribute_record                      = NULL;

	result = fshfs_test_file_entry_context_close(
	          &context );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = NULL;

	operation_values.path = "/hello.txt";

	result = fshfs_test_file_entry_context_open(
	          &context,
	          image,
	          &operation_values,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = context.file_entry;

	result = libfshfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "user.fork",
	          9,
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_extended_attribute = (libfshfs_internal_extended_attribute_t *) extended_attribute;

	/* Test a fork attribute record without a fork descriptor
	 */
	fork_descriptor = internal_extended_attribute->attribute_record->fork_descriptor;

	internal_extended_attribute->attribute_record->fork_descriptor = NULL;

	result = libfshfs_internal_extended_attribute_get_data_stream(
	          internal_extended_attribute,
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

	internal_extended_attribute->attribute_record->fork_descriptor = fork_descriptor;
	fork_descriptor                                                = NULL;

	/* Test a missing attribute record
	 */
	attribute_record = internal_extended_attribute->attribute_record;

	internal_extended_attribute->attribute_record = NULL;

	result = libfshfs_internal_extended_attribute_get_data_stream(
	          internal_extended_attribute,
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

	internal_extended_attribute->attribute_record = attribute_record;
	attribute_record                              = NULL;

	/* Test an extents array with an extent of which the offset does not fit in 63 bits
	 */
	result = libcdata_array_initialize(
	          &( internal_extended_attribute->extents_array ),
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_extent_initialize(
	          &attribute_extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	attribute_extent->block_number = 0xffffffffUL;

	result = libcdata_array_append_entry(
	          internal_extended_attribute->extents_array,
	          &entry_index,
	          (intptr_t *) attribute_extent,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	attribute_extent = NULL;

	result = libfshfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          &value_int,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "value_int",
	 value_int,
	 1 );

	block_size = internal_extended_attribute->io_handle->block_size;

	internal_extended_attribute->io_handle->block_size = 0xffffffffUL;

	result = libfshfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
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

	internal_extended_attribute->io_handle->block_size = block_size;

	result = libfshfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_extended_attribute = NULL;

	result = fshfs_test_file_entry_context_close(
	          &context );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = NULL;

	/* Test creating a file entry of a directory entry without a catalog record
	 */
	result = libfshfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_file_entry_initialize(
	          &file_entry,
	          &io_handle_value,
	          NULL,
	          &file_system_value,
	          directory_entry,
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

	result = libfshfs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a com.apple.decmpfs attribute of 2 bytes, which is smaller than its header.
	 * The size is stored in the 4 bytes before the "fpmc" signature
	 */
	for( image_offset = 10 * 4096;
	     image_offset < ( ( 11 * 4096 ) - 4 );
	     image_offset++ )
	{
		if( memory_compare(
		     &( image[ image_offset ] ),
		     "fpmc",
		     4 ) == 0 )
		{
			image[ image_offset - 1 ] = 2;

			break;
		}
	}
	operation_values.path = "/zfile.txt";

	result = fshfs_test_file_entry_context_open(
	          &context,
	          image,
	          &operation_values,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = context.file_entry;

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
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

	result = fshfs_test_file_entry_context_close(
	          &context );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = NULL;

	/* Test a compressed file with a data fork that is not empty
	 */
	result = fshfs_test_data_build_synthetic_hfsplus(
	          image,
	          FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	image_offset = fshfs_test_data_get_catalog_record_data_offset(
	                image,
	                FSHFS_TEST_DATA_ZFILE_TXT_RECORD_INDEX );

	image[ image_offset + 88 + 7 ] = 1;

	operation_values.path = "/zfile.txt";

	result = fshfs_test_file_entry_context_open(
	          &context,
	          image,
	          &operation_values,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = context.file_entry;

	result = libfshfs_file_entry_get_size(
	          file_entry,
	          &size,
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

	result = fshfs_test_file_entry_context_close(
	          &context );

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
	/* Restore the values that were replaced
	 */
	if( compressed_data_attribute_record != NULL )
	{
		internal_file_entry->compressed_data_attribute_record = compressed_data_attribute_record;
	}
	if( ( attribute_record != NULL )
	 && ( internal_extended_attribute != NULL ) )
	{
		internal_extended_attribute->attribute_record = attribute_record;
	}
	if( fork_descriptor != NULL )
	{
		internal_extended_attribute->attribute_record->fork_descriptor = fork_descriptor;
	}
	if( attribute_extent != NULL )
	{
		libfshfs_extent_free(
		 &attribute_extent,
		 NULL );
	}
	if( internal_extended_attribute != NULL )
	{
		libfshfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfshfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	fshfs_test_file_entry_context_close(
	 &context );

	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Tests a hard link while functions it depends on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_file_entry_failing_functions_hard_link(
     void )
{
	fshfs_test_file_entry_operation_values_t operation_values[ 5 ] = {
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_IDENTIFIER, 1, 20 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_LINK_IDENTIFIER, 1, 16 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_SIZE, 1, 13 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_GET_NUMBER_OF_LINKS, 1, 1 },
		{ "/hello.txt", FSHFS_TEST_FILE_ENTRY_OPERATION_FREE_FILE_ENTRY, 1, 0 } };

	uint8_t *file_record_data = NULL;
	uint8_t *image            = NULL;
	void *memcpy_result       = NULL;
	size_t image_offset       = 0;
	int result                = 0;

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

	/* Turn hello.txt into a hard link to the file with identifier 20, which is nested.txt.
	 * A hard link has the flag 0x0020, the type "hlnk" and the creator "hfs+"
	 */
	image_offset = fshfs_test_data_get_catalog_record_data_offset(
	                image,
	                FSHFS_TEST_DATA_HELLO_TXT_RECORD_INDEX );

	file_record_data = &( image[ image_offset ] );

	file_record_data[ 3 ] |= 0x20;
	file_record_data[ 47 ] = 20;

	memcpy_result = memory_copy(
	                 &( file_record_data[ 48 ] ),
	                 "hlnkhfs+",
	                 8 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = fshfs_test_file_entry_run_failing_operations(
	          image,
	          operation_values,
	          5 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	return( 1 );

on_error:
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

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_initialize",
	 fshfs_test_file_entry_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_getters",
	 fshfs_test_file_entry_getters );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_compressed_and_attributes",
	 fshfs_test_file_entry_compressed_and_attributes );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_symlink_resource_and_getters",
	 fshfs_test_file_entry_symlink_resource_and_getters );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_indirect_and_hfs_records",
	 fshfs_test_file_entry_indirect_and_hfs_records );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_failing_functions",
	 fshfs_test_file_entry_failing_functions );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_failing_functions_hard_link",
	 fshfs_test_file_entry_failing_functions_hard_link );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_failing_functions_compressed_resource_fork",
	 fshfs_test_file_entry_failing_functions_compressed_resource_fork );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_internal_error_cases",
	 fshfs_test_file_entry_internal_error_cases );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_free",
	 fshfs_test_file_entry_free );

	FSHFS_TEST_RUN(
	 "libfshfs_file_entry_error_cases",
	 fshfs_test_file_entry_error_cases );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
