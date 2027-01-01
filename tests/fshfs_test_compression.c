/*
 * Library compression type test program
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

#include "../libfshfs/libfshfs_compression.h"
#include "../libfshfs/libfshfs_definitions.h"
#include "../libfshfs/libfshfs_deflate.h"

/* Compressed zlib compressed data block
 */
uint8_t fshfs_test_compression_deflate_compressed_data1[ 24 ] = {
	0x78, 0x9c, 0x63, 0x60, 0x64, 0x62, 0x66, 0x61, 0x65, 0x63, 0xe7, 0xe0, 0xe4, 0xe2, 0xe6, 0xe1,
	0xe5, 0xe3, 0x07, 0x00, 0x02, 0xb8, 0x00, 0x79 };

/* Uncompressed zlib compressed data block
 */
uint8_t fshfs_test_compression_deflate_uncompressed_data1[ 17 ] = {
	0xff, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f };

/* Compressed LZVN compressed data block
 */
uint8_t fshfs_test_compression_lzvn_compressed_data1[ 19 ] = {
	0xe0, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d,
	0x0e, 0x0f, 0x06 };

/* Uncompressed LZVN compressed data block
 */
uint8_t fshfs_test_compression_lzvn_uncompressed_data1[ 17 ] = {
	0x06, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f };

/* Uncompressed raw compressed data block
 */
uint8_t fshfs_test_compression_raw_data1[ 17 ] = {
	0xcc, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f };

/* Compressed LZFSE compressed data block
 */
uint8_t fshfs_test_compression_lzfse_compressed_data1[ 31 ] = {
	0x62, 0x76, 0x78, 0x2d, 0x13, 0x00, 0x00, 0x00, 0x4d, 0x79, 0x20, 0x63, 0x6f, 0x6d, 0x70, 0x72,
	0x65, 0x73, 0x73, 0x65, 0x64, 0x20, 0x66, 0x69, 0x6c, 0x65, 0x0a, 0x62, 0x76, 0x78, 0x24 };

/* Uncompressed LZFSE compressed data block
 */
uint8_t fshfs_test_compression_lzfse_uncompressed_data1[ 17 ] = {
	0xff, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f };

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_decompress_data function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_decompress_data(
     void )
{
	uint8_t expected_uncompressed_data1[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	uint8_t expected_uncompressed_data2[ 19 ] = {
		0x4d, 0x79, 0x20, 0x63, 0x6f, 0x6d, 0x70, 0x72, 0x65, 0x73, 0x73, 0x65, 0x64, 0x20, 0x66, 0x69,
		0x6c, 0x65, 0x0a };

	uint8_t uncompressed_data[ 32 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_uncompressed_data1,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_uncompressed_data1,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzvn_compressed_data1,
	          19,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_uncompressed_data1,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzvn_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_uncompressed_data1,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_raw_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_uncompressed_data1,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzfse_compressed_data1,
	          31,
	          LIBFSHFS_COMPRESSION_METHOD_LZFSE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 19 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_uncompressed_data2,
	          19 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzfse_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_LZFSE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          expected_uncompressed_data1,
	          16 );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          NULL,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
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

/* TODO check if this test is correct
 */
	result = libfshfs_decompress_data(
	          uncompressed_data,
	          16,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          -1,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          NULL,
	          &uncompressed_data_size,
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

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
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

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_uncompressed_data1,
	          (size_t) SSIZE_MAX + 1,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	uncompressed_data_size = 0;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	uncompressed_data_size = (size_t) SSIZE_MAX + 1;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	/* Test with unsupported raw compressed data
	 */
	uncompressed_data_size = 32;

	fshfs_test_compression_raw_data1[ 0 ] = 0x00;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_raw_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_RAW,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	fshfs_test_compression_raw_data1[ 0 ] = 0xcc;

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSHFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	uncompressed_data_size = 32;

	/* Test libfshfs_decompress_data with memcpy failing
	 */
	fshfs_test_memcpy_attempts_before_fail = 0;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	if( fshfs_test_memcpy_attempts_before_fail != -1 )
	{
		fshfs_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzvn_uncompressed_data1,
	          (size_t) SSIZE_MAX + 1,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	uncompressed_data_size = 0;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzvn_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	uncompressed_data_size = (size_t) SSIZE_MAX + 1;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzvn_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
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

#if defined( HAVE_FSHFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	uncompressed_data_size = 32;

	/* Test libfshfs_decompress_data with memcpy failing
	 */
	fshfs_test_memcpy_attempts_before_fail = 0;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzvn_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	if( fshfs_test_memcpy_attempts_before_fail != -1 )
	{
		fshfs_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test DEFLATE buffer too small (returns 0), corrupt DEFLATE data, corrupt LZVN,
	 * and uncompressed marker (0xff) exceeding output buffer size
	 */
	uncompressed_data_size = 4;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          expected_uncompressed_data1,
	          16,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	uncompressed_data_size = 4;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_lzvn_uncompressed_data1,
	          17,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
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

	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_LZVN,
	          uncompressed_data,
	          &uncompressed_data_size,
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

/* Tests the libfshfs_decompress_data function with a small buffer and unsupported data
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_decompress_data_invalid_sizes(
     void )
{
	uint8_t invalid_data[ 8 ]       = { 0 };
	uint8_t uncompressed_data[ 32 ] = { 0 };

	libcerror_error_t *error        = NULL;
	size_t uncompressed_data_size   = 4;
	int result                      = 0;

#if defined( HAVE_FSHFS_TEST_MEMORY ) && defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS )

	/* Test zlib failing to allocate memory
	 */
	fshfs_test_malloc_attempts_before_fail = 0;

	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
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

		FSHFS_TEST_ASSERT_EQUAL_SIZE(
		 "uncompressed_data_size",
		 uncompressed_data_size,
		 (size_t) 0 );

		FSHFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	uncompressed_data_size = 4;

#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) && defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS ) */

	/* Test a buffer that is too small, where only the zlib library indicates a larger size
	 */
	result = libfshfs_decompress_data(
	          fshfs_test_compression_deflate_compressed_data1,
	          24,
	          LIBFSHFS_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

#if defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS )
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 8 );

#else
	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSHFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS ) */

	/* Test LZFSE data without a block signature
	 */
	uncompressed_data_size = 32;

	result = libfshfs_decompress_data(
	          invalid_data,
	          8,
	          LIBFSHFS_COMPRESSION_METHOD_LZFSE,
	          uncompressed_data,
	          &uncompressed_data_size,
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

#if defined( HAVE_FSHFS_TEST_MEMORY )

/* Tests the libfshfs_deflate decompression functions while functions they depend on fail
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_deflate_decompress_failing_memory(
     void )
{
	/* zlib stream with a fixed Huffman block
	 */
	uint8_t fixed_stream[ 63 ] = {
		0x78, 0x01, 0x2b, 0xc9, 0x48, 0x55, 0x28, 0x2c, 0xcd, 0x4c, 0xce, 0x56, 0x48, 0x2a, 0xca, 0x2f,
		0xcf, 0x53, 0x48, 0xcb, 0xaf, 0x50, 0xc8, 0x2a, 0xcd, 0x2d, 0x28, 0x56, 0xc8, 0x2f, 0x4b, 0x2d,
		0x52, 0x28, 0x01, 0x4a, 0xe7, 0x24, 0x56, 0x55, 0x2a, 0xa4, 0xe4, 0xa7, 0xeb, 0x80, 0x79, 0x44,
		0x2b, 0x4e, 0x44, 0x03, 0x49, 0x58, 0x40, 0x32, 0x1c, 0x00, 0x00, 0x54, 0xb1, 0x32, 0x21 };
	/* zlib stream with a dynamic Huffman block
	 */
	uint8_t dynamic_stream[ 102 ] = {
		0x78, 0xda, 0x65, 0x4f, 0x41, 0x12, 0x00, 0x21, 0x08, 0x7a, 0x2b, 0x0a, 0xff, 0xff, 0xc2, 0x02,
		0x79, 0xdb, 0x6a, 0x72, 0x14, 0x02, 0x82, 0x08, 0x62, 0x66, 0x01, 0x61, 0xb0, 0x04, 0xc0, 0xc1,
		0xed, 0x0c, 0x04, 0x63, 0xd3, 0x06, 0x8f, 0x58, 0x4c, 0xf8, 0x2f, 0x33, 0x86, 0x41, 0xcc, 0x5a,
		0x1f, 0xf7, 0xdb, 0x17, 0x1b, 0xdd, 0x3d, 0x8e, 0x20, 0x4d, 0xc9, 0x61, 0x7b, 0xfc, 0x24, 0x7b,
		0x33, 0xb2, 0x8a, 0xdb, 0xe3, 0xdb, 0x5c, 0x89, 0x16, 0x80, 0x3c, 0x0f, 0xe3, 0xce, 0x4a, 0x8e,
		0x2c, 0x1b, 0x19, 0x27, 0x6e, 0x51, 0xcb, 0xda, 0x7e, 0x1a, 0x39, 0x56, 0x5c, 0xdc, 0x6f, 0xaa,
		0xf9, 0x01, 0x39, 0xee, 0x5b, 0xd9 };
	/* zlib stream with a stored block
	 */
	uint8_t stored_stream[ 27 ] = {
		0x78, 0x01, 0x01, 0x10, 0x00, 0xef, 0xff, 0x74, 0x68, 0x65, 0x20, 0x71, 0x75, 0x69, 0x63, 0x6b,
		0x20, 0x62, 0x72, 0x6f, 0x77, 0x6e, 0x20, 0x33, 0x51, 0x05, 0xe7 };
	uint8_t uncompressed_data[ 256 ];

	const uint8_t *data_sets[ 3 ] = {
		fixed_stream,
		dynamic_stream,
		stored_stream };
	size_t data_sizes[ 3 ] = {
		63, 102, 27 };
	/* The start of the uncompressed data
	 */
	const char *expected_strings[ 3 ] = {
		"the quick brown ",
		"aedadabbcaaeabac",
		"the quick brown " };
	size_t expected_sizes[ 3 ] = {
		136, 240, 16 };
	int *fault_counters[ 3 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int attempt                   = 0;
	int fault_index               = 0;
	int fault_was_used            = 0;
	int result                    = 0;
	int use_zlib_header           = 0;
	int test_number               = 0;

	fault_counters[ 0 ] = &fshfs_test_malloc_attempts_before_fail;
	fault_counters[ 1 ] = &fshfs_test_memcpy_attempts_before_fail;
	fault_counters[ 2 ] = &fshfs_test_memset_attempts_before_fail;

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		/* Without the zlib header the data starts at offset 2 and ends before the checksum
		 */
		for( use_zlib_header = 0;
		     use_zlib_header < 2;
		     use_zlib_header++ )
		{
			for( fault_index = 0;
			     fault_index < 3;
			     fault_index++ )
			{
				attempt = 0;

				do
				{
					uncompressed_data_size = 256;
					uncompressed_data[ 0 ] = 0;

					*( fault_counters[ fault_index ] ) = attempt;

					if( use_zlib_header != 0 )
					{
						result = libfshfs_deflate_decompress_zlib(
						          data_sets[ test_number ],
						          data_sizes[ test_number ],
						          uncompressed_data,
						          &uncompressed_data_size,
						          &error );
					}
					else
					{
						result = libfshfs_deflate_decompress(
						          &( data_sets[ test_number ][ 2 ] ),
						          data_sizes[ test_number ] - 6,
						          uncompressed_data,
						          &uncompressed_data_size,
						          &error );
					}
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

						FSHFS_TEST_ASSERT_EQUAL_SIZE(
						 "uncompressed_data_size",
						 uncompressed_data_size,
						 expected_sizes[ test_number ] );

						result = memory_compare(
						          uncompressed_data,
						          expected_strings[ test_number ],
						          16 );

						FSHFS_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 0 );
					}
					attempt++;
				}
				while( fault_was_used != 0 );
			}
		}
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

#endif /* defined( HAVE_FSHFS_TEST_MEMORY ) */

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
	 "libfshfs_decompress_data",
	 fshfs_test_decompress_data );

	FSHFS_TEST_RUN(
	 "libfshfs_decompress_data_invalid_sizes",
	 fshfs_test_decompress_data_invalid_sizes );

#if defined( HAVE_FSHFS_TEST_MEMORY )

	FSHFS_TEST_RUN(
	 "libfshfs_deflate_decompress_failing_memory",
	 fshfs_test_deflate_decompress_failing_memory );

#endif

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

