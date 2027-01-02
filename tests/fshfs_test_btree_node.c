/*
 * Library btree_node type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_memory.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_libcdata.h"
#include "../libfshfs/libfshfs_btree_node_descriptor.h"
#include "../libfshfs/libfshfs_btree_node.h"
#include "../libfshfs/libfshfs_definitions.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

uint8_t fshfs_test_btree_node_leaf_data[ 32 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x02, 0x00, 0x00,
	0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x16, 0x00, 0x12, 0x00, 0x0e };

uint8_t fshfs_test_btree_node_index_data[ 32 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00,
	0xaa, 0xbb, 0xcc, 0xdd, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x12, 0x00, 0x0e };

/* Tests the libfshfs_btree_node_initialize function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libfshfs_btree_node_t *btree_node = NULL;
	int result                        = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 4;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libfshfs_btree_node_initialize(
	          &btree_node,
	          128,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "btree_node",
	 btree_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_free(
	          &btree_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "btree_node",
	 btree_node );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_btree_node_initialize(
	          NULL,
	          128,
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

	btree_node = (libfshfs_btree_node_t *) 0x12345678UL;

	result = libfshfs_btree_node_initialize(
	          &btree_node,
	          128,
	          &error );

	btree_node = NULL;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_initialize(
	          &btree_node,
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

#if defined( HAVE_FSHFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfshfs_btree_node_initialize with malloc failing
		 */
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_btree_node_initialize(
		          &btree_node,
		          128,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;

			if( btree_node != NULL )
			{
				libfshfs_btree_node_free(
				 &btree_node,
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
			 "btree_node",
			 btree_node );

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
		/* Test libfshfs_btree_node_initialize with memset failing
		 */
		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_btree_node_initialize(
		          &btree_node,
		          128,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;

			if( btree_node != NULL )
			{
				libfshfs_btree_node_free(
				 &btree_node,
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
			 "btree_node",
			 btree_node );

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
	if( btree_node != NULL )
	{
		libfshfs_btree_node_free(
		 &btree_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_btree_node_free function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfshfs_btree_node_free(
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

/* Tests the libfshfs_btree_node_read_data and accessor functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_read_data(
     void )
{
	uint8_t duplicate_offset_data[ 32 ] = {
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x02, 0x00, 0x00,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x16, 0x00, 0x0e, 0x00, 0x0e };
	uint8_t invalid_offset_data[ 32 ]   = {
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x01, 0x00, 0x00,
		0x11, 0x22, 0x33, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x12, 0x00, 0x02 };
	uint8_t invalid_records_data[ 32 ]  = {
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x10, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x0e };
	uint8_t unsorted_offset_data[ 32 ]  = {
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x02, 0x00, 0x00,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x16, 0x00, 0x0e, 0x00, 0x12 };

	const uint8_t *record_data               = NULL;
	libcerror_error_t *error                 = NULL;
	libfshfs_btree_node_t *btree_node        = NULL;
	libfshfs_btree_node_record_t *record     = NULL;
	size_t record_data_size                  = 0;
	uint8_t node_type                        = 0;
	int result                               = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 6;
	int number_of_memset_fail_tests          = 2;
	int test_number                          = 0;
#endif

	/* Initialize test
	 */
	result = libfshfs_btree_node_initialize(
	          &btree_node,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test leaf node read_data
	 */
	result = libfshfs_btree_node_read_data(
	          btree_node,
	          fshfs_test_btree_node_leaf_data,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_btree_node_is_leaf_node(
	          btree_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_is_branch_node(
	          btree_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_btree_node_get_node_type(
	          btree_node,
	          &node_type,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT8(
	 "node_type",
	 node_type,
	 LIBFSHFS_BTREE_NODE_TYPE_LEAF_NODE );

	result = libfshfs_btree_node_get_record_by_index(
	          btree_node,
	          0,
	          &record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	result = libfshfs_btree_node_get_record_data_by_index(
	          btree_node,
	          0,
	          &record_data,
	          &record_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_data",
	 record_data );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "record_data_size",
	 record_data_size,
	 (size_t) 12 );

	result = libfshfs_btree_node_get_record_data_by_index(
	          btree_node,
	          1,
	          &record_data,
	          &record_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "record_data_size",
	 record_data_size,
	 (size_t) 8 );

	/* Test error cases
	 */
	result = libfshfs_btree_node_is_branch_node(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_is_leaf_node(
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_node_type(
	          NULL,
	          &node_type,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_node_type(
	          btree_node,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_record_by_index(
	          NULL,
	          0,
	          &record,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_record_by_index(
	          btree_node,
	          0,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_record_data_by_index(
	          NULL,
	          0,
	          &record_data,
	          &record_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_record_data_by_index(
	          btree_node,
	          0,
	          NULL,
	          &record_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_record_data_by_index(
	          btree_node,
	          0,
	          &record_data,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_get_record_data_by_index(
	          btree_node,
	          99,
	          &record_data,
	          &record_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_read_data(
	          NULL,
	          fshfs_test_btree_node_leaf_data,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_read_data(
	          btree_node,
	          NULL,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_read_data(
	          btree_node,
	          fshfs_test_btree_node_leaf_data,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_read_data(
	          btree_node,
	          invalid_records_data,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_read_data(
	          btree_node,
	          invalid_offset_data,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_read_data(
	          btree_node,
	          duplicate_offset_data,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsorted record offsets
	 */
	result = libfshfs_btree_node_read_data(
	          btree_node,
	          unsorted_offset_data,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfshfs_btree_node_read_file_io_handle error cases
	 */
	result = libfshfs_btree_node_read_file_io_handle(
	          NULL,
	          NULL,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_btree_node_read_file_io_handle(
	          btree_node,
	          NULL,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fshfs_test_malloc_attempts_before_fail = test_number;

		result = libfshfs_btree_node_read_data(
		          btree_node,
		          fshfs_test_btree_node_leaf_data,
		          32,
		          &error );

		if( fshfs_test_malloc_attempts_before_fail != -1 )
		{
			fshfs_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		fshfs_test_memset_attempts_before_fail = test_number;

		result = libfshfs_btree_node_read_data(
		          btree_node,
		          fshfs_test_btree_node_leaf_data,
		          32,
		          &error );

		if( fshfs_test_memset_attempts_before_fail != -1 )
		{
			fshfs_test_memset_attempts_before_fail = -1;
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

	result = libfshfs_btree_node_free(
	          &btree_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test index/branch node
	 */
	result = libfshfs_btree_node_initialize(
	          &btree_node,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_read_data(
	          btree_node,
	          fshfs_test_btree_node_index_data,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_is_branch_node(
	          btree_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_is_leaf_node(
	          btree_node,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfshfs_btree_node_free(
	          &btree_node,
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
	if( btree_node != NULL )
	{
		libfshfs_btree_node_free(
		 &btree_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_btree_node functions with missing values
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_missing_values(
     void )
{
	libcerror_error_t *error          = NULL;
	libfshfs_btree_node_t *btree_node = NULL;
	const uint8_t *record_data        = NULL;
	size_t record_data_size           = 0;
	uint8_t node_type                 = 0;
	int entry_index                   = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfshfs_btree_node_initialize(
	          &btree_node,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          btree_node->records_array,
	          &entry_index,
	          NULL,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a missing node record
	 */
	result = libfshfs_btree_node_get_record_data_by_index(
	          btree_node,
	          0,
	          &record_data,
	          &record_data_size,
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
	 "record_data",
	 record_data );

	result = libfshfs_btree_node_descriptor_free(
	          &( btree_node->descriptor ),
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a node without a node descriptor
	 */
	result = libfshfs_btree_node_is_branch_node(
	          btree_node,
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

	result = libfshfs_btree_node_is_leaf_node(
	          btree_node,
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

	result = libfshfs_btree_node_get_node_type(
	          btree_node,
	          &node_type,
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

	result = libfshfs_btree_node_free(
	          &btree_node,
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
	if( btree_node != NULL )
	{
		libfshfs_btree_node_free(
		 &btree_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfshfs_btree_node_read_data function with a level that is out of bounds
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_read_data_invalid_level(
     void )
{
	/* A node descriptor with a level of 9
	 */
	uint8_t data[ 32 ]                = { 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 9 };

	libcerror_error_t *error          = NULL;
	libfshfs_btree_node_t *btree_node = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfshfs_btree_node_initialize(
	          &btree_node,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfshfs_btree_node_read_data(
	          btree_node,
	          data,
	          32,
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

	result = libfshfs_btree_node_free(
	          &btree_node,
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
	if( btree_node != NULL )
	{
		libfshfs_btree_node_free(
		 &btree_node,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

#if defined( HAVE_FSHFS_TEST_MEMORY ) && defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_btree_node_read_data function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_btree_node_read_data_failing_memory(
     void )
{
	const uint8_t *data_sets[ 2 ];
	uint8_t many_records_data[ 256 ];
	size_t data_sizes[ 2 ];
	int expected_number_of_records[ 2 ];
	int *fault_counters[ 4 ];

	libcerror_error_t *error          = NULL;
	libfshfs_btree_node_t *btree_node = NULL;
	int attempt                       = 0;
	int data_index                    = 0;
	int fault_index                   = 0;
	int fault_was_used                = 0;
	int number_of_records             = 0;
	int record_index                  = 0;
	int result                        = 0;
	void *memset_result               = NULL;

	data_sets[ 0 ]  = fshfs_test_btree_node_leaf_data;
	data_sizes[ 0 ] = 32;

	expected_number_of_records[ 0 ] = 2;

	data_sets[ 1 ]  = many_records_data;
	data_sizes[ 1 ] = 256;

	expected_number_of_records[ 1 ] = 40;

	/* A leaf node with 40 records of 2 bytes, which requires the records array to grow
	 */
	memset_result = memory_set(
	                 many_records_data,
	                 0,
	                 256 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	many_records_data[ 8 ]  = 0xff;
	many_records_data[ 9 ]  = 1;
	many_records_data[ 11 ] = 40;

	for( record_index = 0;
	     record_index <= 40;
	     record_index++ )
	{
		many_records_data[ 255 - ( record_index * 2 ) ] = (uint8_t) ( 14 + ( record_index * 2 ) );
	}
	fault_counters[ 0 ] = &fshfs_test_malloc_attempts_before_fail;
	fault_counters[ 1 ] = &fshfs_test_memcpy_attempts_before_fail;
	fault_counters[ 2 ] = &fshfs_test_memset_attempts_before_fail;
	fault_counters[ 3 ] = &fshfs_test_realloc_attempts_before_fail;

	for( data_index = 0;
	     data_index < 2;
	     data_index++ )
	{
		for( fault_index = 0;
		     fault_index < 4;
		     fault_index++ )
		{
			attempt = 0;

			do
			{
				result = libfshfs_btree_node_initialize(
				          &btree_node,
				          512,
				          &error );

				FSHFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*( fault_counters[ fault_index ] ) = attempt;

				result = libfshfs_btree_node_read_data(
				          btree_node,
				          data_sets[ data_index ],
				          data_sizes[ data_index ],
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

					result = libcdata_array_get_number_of_entries(
					          btree_node->records_array,
					          &number_of_records,
					          &error );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					FSHFS_TEST_ASSERT_EQUAL_INT(
					 "number_of_records",
					 number_of_records,
					 expected_number_of_records[ data_index ] );
				}
				result = libfshfs_btree_node_free(
				          &btree_node,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( btree_node != NULL )
	{
		libfshfs_btree_node_free(
		 &btree_node,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) && defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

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
	 "libfshfs_btree_node_initialize",
	 fshfs_test_btree_node_initialize );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_node_free",
	 fshfs_test_btree_node_free );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_node_read_data",
	 fshfs_test_btree_node_read_data );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_node_missing_values",
	 fshfs_test_btree_node_missing_values );

	FSHFS_TEST_RUN(
	 "libfshfs_btree_node_read_data_invalid_level",
	 fshfs_test_btree_node_read_data_invalid_level );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

#if defined( HAVE_FSHFS_TEST_MEMORY ) && defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

	FSHFS_TEST_RUN(
	 "libfshfs_btree_node_read_data_failing_memory",
	 fshfs_test_btree_node_read_data_failing_memory );

#endif

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

