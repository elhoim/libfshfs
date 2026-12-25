/*
 * Library name functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fshfs_test_libcerror.h"
#include "fshfs_test_libfshfs.h"
#include "fshfs_test_libuna.h"
#include "fshfs_test_macros.h"
#include "fshfs_test_types.h"
#include "fshfs_test_unicode_case_folding_mappings.h"
#include "fshfs_test_unicode_decomposition_mappings.h"
#include "fshfs_test_unused.h"

#include "../libfshfs/libfshfs_name.h"

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

/* Tests the libfshfs_name_case_folding_mappings
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_case_folding_mappings(
     void )
{
	fshfs_test_unicode_case_folding_mapping_t *mapping = NULL;
	libuna_unicode_character_t unicode_character       = 0;
	int mapping_index                                  = 0;

	for( mapping_index = 0;
	     mapping_index < 1325;
	     mapping_index++ )
	{
		mapping           = &( fshfs_test_unicode_case_folding_mappings[ mapping_index ] );
		unicode_character = mapping->unicode_character;

		libfshfs_name_get_case_folding_mapping(
		 unicode_character );

		/* HFS+ does not fold the case of characters of U+10000 and larger
		 */
		if( mapping->unicode_character >= 0x00010000UL )
		{
			if( unicode_character != mapping->unicode_character )
			{
				goto on_error;
			}
		}
		else if( unicode_character != mapping->character )
		{
			goto on_error;
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfshfs_name_is_ignored_character macro
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_is_ignored_character(
     void )
{
	uint32_t ignored_characters[ 16 ]            = {
		0x200c, 0x200d, 0x200e, 0x200f, 0x202a, 0x202b, 0x202c, 0x202d, 0x202e,
		0x206a, 0x206b, 0x206c, 0x206d, 0x206e, 0x206f, 0xfeff };

	libuna_unicode_character_t unicode_character = 0;
	int character_index                          = 0;
	int expected_result                          = 0;
	int result                                   = 0;

	for( unicode_character = 0;
	     unicode_character <= 0x0010ffffUL;
	     unicode_character++ )
	{
		expected_result = 0;

		if( ( character_index < 16 )
		 && ( unicode_character == ignored_characters[ character_index ] ) )
		{
			expected_result = 1;

			character_index++;
		}
		result = libfshfs_name_is_ignored_character(
		          unicode_character );

		if( result != expected_result )
		{
			goto on_error;
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfshfs_name_decomposition_mappings
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_decomposition_mappings(
     void )
{
	libfshfs_name_decomposition_mapping_t single_nfd_mapping = { 1, { 0 } };

	fshfs_test_unicode_decomposition_mapping_t *mapping      = NULL;
	libfshfs_name_decomposition_mapping_t *nfd_mapping       = NULL;
	libuna_unicode_character_t unicode_character             = 0;
	int character_index                                      = 0;
	int mapping_index                                        = 0;

	for( mapping_index = 0;
	     mapping_index < 30592;
	     mapping_index++ )
	{
		mapping           = &( fshfs_test_unicode_nfd_mappings[ mapping_index ] );
		unicode_character = mapping->unicode_character;

		libfshfs_name_get_decomposition_mapping(
		 unicode_character,
		 nfd_mapping,
		 single_nfd_mapping );

		if( mapping->number_of_characters != nfd_mapping->number_of_characters )
		{
			goto on_error;
		}
		for( character_index = 0;
		     character_index < mapping->number_of_characters;
		     character_index++ )
		{
			if( mapping->characters[ character_index ] != nfd_mapping->characters[ character_index ] )
			{
				goto on_error;
			}
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfshfs_name_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_get_utf8_string_size(
     void )
{
	uint8_t name_byte_stream[ 4 ]  = { 'T', 'e', 's', 't' };
	uint8_t name_utf16_stream[ 8 ] = { 0, 'T', 0, 'e', 0, 's', 0, 't' };
	libcerror_error_t *error       = NULL;
	size_t utf8_string_size        = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_get_utf8_string_size(
	          name_byte_stream,
	          4,
	          LIBUNA_CODEPAGE_MAC_ROMAN,
	          &utf8_string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_get_utf8_string_size(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &utf8_string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_get_utf8_string_size(
	          NULL,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

	result = libfshfs_name_get_utf8_string_size(
	          name_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

	result = libfshfs_name_get_utf8_string_size(
	          name_utf16_stream,
	          8,
	          -1,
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

	result = libfshfs_name_get_utf8_string_size(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

/* Tests the libfshfs_name_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_get_utf8_string(
     void )
{
	uint8_t utf8_string[ 32 ];

	uint8_t name_byte_stream[ 4 ]  = { 'T', 'e', 's', 't' };
	uint8_t name_utf16_stream[ 8 ] = { 0, 'T', 0, 'e', 0, 's', 0, 't' };
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_get_utf8_string(
	          name_byte_stream,
	          4,
	          LIBUNA_CODEPAGE_MAC_ROMAN,
	          utf8_string,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_get_utf8_string(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_get_utf8_string(
	          NULL,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string,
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

	result = libfshfs_name_get_utf8_string(
	          name_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string,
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

	result = libfshfs_name_get_utf8_string(
	          name_utf16_stream,
	          8,
	          -1,
	          utf8_string,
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

	result = libfshfs_name_get_utf8_string(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          NULL,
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

	result = libfshfs_name_get_utf8_string(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfshfs_name_compare_with_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_compare_with_utf8_string(
     void )
{
	uint8_t utf8_string_equal[ 6 ]         = { 'e', 'q', 'u', 'a', 'l', 0 };
	uint8_t utf8_string_greater[ 7 ]       = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]          = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]          = { 'm', 'o', 'r', 'e' };
	uint8_t name_utf16_stream_equal[ 10 ]  = { 0, 'e', 0, 'q', 0, 'u', 0, 'a', 0, 'l' };
	uint8_t name_utf16_stream_great[ 10 ]  = { 0, 'g', 0, 'r', 0, 'e', 0, 'a', 0, 't' };
	uint8_t name_utf16_stream_less[ 8 ]    = { 0, 'l', 0, 'e', 0, 's', 0, 's' };
	uint8_t name_utf16_stream_lesser[ 12 ] = { 0, 'l', 0, 'e', 0, 's', 0, 's', 0, 'e', 0, 'r' };
	uint8_t name_utf16_stream_more[ 8 ]    = { 0, 'm', 0, 'o', 0, 'r', 0, 'e' };
	uint8_t utf8_string_nul[ 3 ]           = { 0xe2, 0x90, 0x80 };
	uint8_t name_utf16_stream_nul[ 2 ]     = { 0, 0 };
	uint8_t utf8_string_e000[ 3 ]          = { 0xee, 0x80, 0x80 };
	uint8_t utf8_string_1f600[ 4 ]         = { 0xf0, 0x9f, 0x98, 0x80 };
	uint8_t utf8_string_ffff[ 3 ]          = { 0xef, 0xbf, 0xbf };
	uint8_t name_utf16_stream_e000[ 2 ]    = { 0xe0, 0x00 };
	uint8_t name_utf16_stream_1f600[ 4 ]   = { 0xd8, 0x3d, 0xde, 0x00 };
	uint8_t name_utf16_stream_ffff[ 2 ]    = { 0xff, 0xff };
	uint8_t utf8_string_e5[ 2 ]            = { 0xc3, 0xa5 };
	uint8_t utf8_string_1fb[ 2 ]           = { 0xc7, 0xbb };
	uint8_t name_utf16_stream_a[ 2 ]       = { 0, 'a' };
	uint8_t name_utf16_stream_a_30a[ 4 ]   = { 0, 'a', 0x03, 0x0a };
	uint8_t utf8_string_a[ 1 ]             = { 'a' };
	uint8_t utf8_string_a_200d[ 4 ]        = { 'a', 0xe2, 0x80, 0x8d };
	uint8_t utf8_string_ab[ 2 ]            = { 'a', 'b' };
	uint8_t utf8_string_ac[ 2 ]            = { 'a', 'c' };
	uint8_t utf8_string_ignored[ 8 ]       = { 0xef, 0xbb, 0xbf, 'a', 0xe2, 0x80, 0x8d, 'b' };
	uint8_t name_utf16_stream_a_200d[ 4 ]  = { 0, 'a', 0x20, 0x0d };
	uint8_t name_utf16_stream_ignored[ 8 ] = { 0xfe, 0xff, 0, 'a', 0x20, 0x0d, 0, 'b' };
	uint8_t name_utf16_stream_ac[ 4 ]      = { 0, 'a', 0, 'c' };
	uint8_t name_utf16_stream_e5_200d[ 6 ] = { 0, 'a', 0x20, 0x0d, 0x03, 0x0a };
	uint8_t utf8_string_10428[ 4 ]         = { 0xf0, 0x90, 0x90, 0xa8 };
	uint8_t utf8_string_10400[ 4 ]         = { 0xf0, 0x90, 0x90, 0x80 };
	uint8_t name_utf16_stream_10400[ 4 ]   = { 0xd8, 0x01, 0xdc, 0 };
	uint8_t name_utf16_stream_10428[ 4 ]   = { 0xd8, 0x01, 0xdc, 0x28 };
	libcerror_error_t *error               = NULL;
	int result                             = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_equal,
	          5,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_equal,
	          6,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_great,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_greater,
	          7,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_less,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_more,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_more,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_less,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_lesser,
	          12,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_less,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the order of U+0, which is stored for U+2400
	 */
	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_less,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_less,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_nul,
	          3,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_nul,
	          3,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_less,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the order of U+E000, U+FFFF and U+1F600, which is stored as 0xd83d 0xde00
	 */
	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_e000,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_1f600,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_e000,
	          3,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_e000,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_1f600,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_e000,
	          3,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_nul,
	          3,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_1f600,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_ffff,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_1f600,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_ffff,
	          3,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a name that ends before the decomposition of the last character of the string
	 */
	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_e5,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_e5,
	          2,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a_30a,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_e5,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a_30a,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_1fb,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters that are ignored if case folding is used
	 */
	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a_200d,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_a,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a_200d,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_a,
	          1,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_a_200d,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_a_200d,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_ignored,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_ab,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_ignored,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_ac,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_ac,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_ignored,
	          8,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_a_200d,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_e5,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_e5_200d,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_e5,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters of U+10000 and larger, which are not case folded
	 */
	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_10400,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_10428,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_10428,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_10400,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_10400,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_10400,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_compare_with_utf8_string(
	          NULL,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_equal,
	          5,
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

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_equal,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_equal,
	          5,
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

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          NULL,
	          5,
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

	result = libfshfs_name_compare_with_utf8_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf8_string_equal,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libfshfs_name_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_get_utf16_string_size(
     void )
{
	uint8_t name_byte_stream[ 4 ]  = { 'T', 'e', 's', 't' };
	uint8_t name_utf16_stream[ 8 ] = { 0, 'T', 0, 'e', 0, 's', 0, 't' };
	libcerror_error_t *error       = NULL;
	size_t utf16_string_size       = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_get_utf16_string_size(
	          name_byte_stream,
	          4,
	          LIBUNA_CODEPAGE_MAC_ROMAN,
	          &utf16_string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_get_utf16_string_size(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          &utf16_string_size,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_get_utf16_string_size(
	          NULL,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

	result = libfshfs_name_get_utf16_string_size(
	          name_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

	result = libfshfs_name_get_utf16_string_size(
	          name_utf16_stream,
	          8,
	          -1,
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

	result = libfshfs_name_get_utf16_string_size(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

/* Tests the libfshfs_name_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_get_utf16_string(
     void )
{
	uint16_t utf16_string[ 32 ];

	uint8_t name_byte_stream[ 4 ]  = { 'T', 'e', 's', 't' };
	uint8_t name_utf16_stream[ 8 ] = { 0, 'T', 0, 'e', 0, 's', 0, 't' };
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_get_utf16_string(
	          name_byte_stream,
	          4,
	          LIBUNA_CODEPAGE_MAC_ROMAN,
	          utf16_string,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_get_utf16_string(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string,
	          32,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_get_utf16_string(
	          NULL,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string,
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

	result = libfshfs_name_get_utf16_string(
	          name_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string,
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

	result = libfshfs_name_get_utf16_string(
	          name_utf16_stream,
	          8,
	          -1,
	          utf16_string,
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

	result = libfshfs_name_get_utf16_string(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          NULL,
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

	result = libfshfs_name_get_utf16_string(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfshfs_name_compare_with_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_compare_with_utf16_string(
     void )
{
	uint16_t utf16_string_equal[ 6 ]       = { 'e', 'q', 'u', 'a', 'l', 0 };
	uint16_t utf16_string_greater[ 7 ]     = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint16_t utf16_string_less[ 4 ]        = { 'l', 'e', 's', 's' };
	uint16_t utf16_string_more[ 4 ]        = { 'm', 'o', 'r', 'e' };
	uint8_t name_utf16_stream_equal[ 10 ]  = { 0, 'e', 0, 'q', 0, 'u', 0, 'a', 0, 'l' };
	uint8_t name_utf16_stream_great[ 10 ]  = { 0, 'g', 0, 'r', 0, 'e', 0, 'a', 0, 't' };
	uint8_t name_utf16_stream_less[ 10 ]   = { 0, 'l', 0, 'e', 0, 's', 0, 's' };
	uint8_t name_utf16_stream_lesser[ 12 ] = { 0, 'l', 0, 'e', 0, 's', 0, 's', 0, 'e', 0, 'r' };
	uint8_t name_utf16_stream_more[ 10 ]   = { 0, 'm', 0, 'o', 0, 'r', 0, 'e' };
	uint16_t utf16_string_nul[ 1 ]         = { 0x2400 };
	uint8_t name_utf16_stream_nul[ 2 ]     = { 0, 0 };
	uint16_t utf16_string_e000[ 1 ]        = { 0xe000 };
	uint16_t utf16_string_1f600[ 2 ]       = { 0xd83d, 0xde00 };
	uint16_t utf16_string_ffff[ 1 ]        = { 0xffff };
	uint8_t name_utf16_stream_e000[ 2 ]    = { 0xe0, 0x00 };
	uint8_t name_utf16_stream_1f600[ 4 ]   = { 0xd8, 0x3d, 0xde, 0x00 };
	uint8_t name_utf16_stream_ffff[ 2 ]    = { 0xff, 0xff };
	uint16_t utf16_string_e5[ 1 ]          = { 0x00e5 };
	uint16_t utf16_string_1fb[ 1 ]         = { 0x01fb };
	uint8_t name_utf16_stream_a[ 2 ]       = { 0, 'a' };
	uint8_t name_utf16_stream_a_30a[ 4 ]   = { 0, 'a', 0x03, 0x0a };
	uint16_t utf16_string_a[ 1 ]           = { 'a' };
	uint16_t utf16_string_a_200d[ 2 ]      = { 'a', 0x200d };
	uint16_t utf16_string_ab[ 2 ]          = { 'a', 'b' };
	uint16_t utf16_string_ac[ 2 ]          = { 'a', 'c' };
	uint16_t utf16_string_ignored[ 4 ]     = { 0xfeff, 'a', 0x200d, 'b' };
	uint8_t name_utf16_stream_a_200d[ 4 ]  = { 0, 'a', 0x20, 0x0d };
	uint8_t name_utf16_stream_ignored[ 8 ] = { 0xfe, 0xff, 0, 'a', 0x20, 0x0d, 0, 'b' };
	uint8_t name_utf16_stream_ac[ 4 ]      = { 0, 'a', 0, 'c' };
	uint8_t name_utf16_stream_e5_200d[ 6 ] = { 0, 'a', 0x20, 0x0d, 0x03, 0x0a };
	uint16_t utf16_string_10428[ 2 ]       = { 0xd801, 0xdc28 };
	uint16_t utf16_string_10400[ 2 ]       = { 0xd801, 0xdc00 };
	uint8_t name_utf16_stream_10400[ 4 ]   = { 0xd8, 0x01, 0xdc, 0 };
	uint8_t name_utf16_stream_10428[ 4 ]   = { 0xd8, 0x01, 0xdc, 0x28 };
	libcerror_error_t *error               = NULL;
	int result                             = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_equal,
	          5,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_equal,
	          6,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_great,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_greater,
	          7,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_less,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_more,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_more,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_less,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_lesser,
	          12,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_less,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the order of U+0, which is stored for U+2400
	 */
	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_less,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_less,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_nul,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_nul,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_less,
	          4,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the order of U+E000, U+FFFF and U+1F600, which is stored as 0xd83d 0xde00
	 */
	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_e000,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_1f600,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_e000,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_e000,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_1f600,
	          2,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_e000,
	          1,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_nul,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_1f600,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_ffff,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_1f600,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_ffff,
	          1,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a name that ends before the decomposition of the last character of the string
	 */
	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_e5,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_e5,
	          1,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a_30a,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_e5,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a_30a,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_1fb,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters that are ignored if case folding is used
	 */
	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a_200d,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_a,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a_200d,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_a,
	          1,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_a_200d,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_a_200d,
	          2,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_ignored,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_ab,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_ignored,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_ac,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_ac,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_ignored,
	          4,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_a_200d,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_e5,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_e5_200d,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_e5,
	          1,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters of U+10000 and larger, which are not case folded
	 */
	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_10400,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_10428,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_10428,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_10400,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_10400,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_10400,
	          2,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_compare_with_utf16_string(
	          NULL,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_equal,
	          5,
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

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_equal,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_equal,
	          5,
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

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          NULL,
	          5,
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

	result = libfshfs_name_compare_with_utf16_string(
	          name_utf16_stream_equal,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          utf16_string_equal,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libfshfs_name_calculate_hash function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_calculate_hash(
     void )
{
	uint8_t name_byte_stream[ 4 ]           = { 'T', 'e', 's', 't' };
	uint8_t name_utf16_stream[ 8 ]          = { 0, 'T', 0, 'e', 0, 's', 0, 't' };
	uint8_t name_utf16_stream_ignored[ 10 ] = { 0, 'T', 0x20, 0x0d, 0, 'e', 0, 's', 0, 't' };
	libcerror_error_t *error                = NULL;
	uint32_t name_hash                      = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_calculate_hash(
	          name_byte_stream,
	          4,
	          LIBUNA_CODEPAGE_MAC_ROMAN,
	          0,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x9d989383UL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_calculate_hash(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x9d989383UL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters that are ignored if case folding is used
	 */
	result = libfshfs_name_calculate_hash(
	          name_utf16_stream_ignored,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0xd19c6b23UL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_calculate_hash(
	          name_utf16_stream_ignored,
	          10,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x78e4262cUL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_calculate_hash(
	          NULL,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash(
	          name_utf16_stream,
	          0,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash(
	          name_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash(
	          name_utf16_stream,
	          8,
	          -1,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash(
	          name_utf16_stream,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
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

/* Tests the libfshfs_name_calculate_hash_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_calculate_hash_utf8_string(
     void )
{
	uint8_t name_utf8_string[ 5 ]    = { 'T', 'e', 's', 't', 0 };
	uint8_t utf8_string_ignored[ 7 ] = { 'T', 0xe2, 0x80, 0x8d, 'e', 's', 't' };
	libcerror_error_t *error         = NULL;
	uint32_t name_hash               = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_calculate_hash_utf8_string(
	          name_utf8_string,
	          4,
	          0,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x9d989383UL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters that are ignored if case folding is used
	 */
	result = libfshfs_name_calculate_hash_utf8_string(
	          utf8_string_ignored,
	          7,
	          1,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0xd19c6b23UL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_calculate_hash_utf8_string(
	          utf8_string_ignored,
	          7,
	          0,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x78e4262cUL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_calculate_hash_utf8_string(
	          NULL,
	          4,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash_utf8_string(
	          name_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash_utf8_string(
	          name_utf8_string,
	          4,
	          0,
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

/* Tests the libfshfs_name_calculate_hash_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_calculate_hash_utf16_string(
     void )
{
	uint16_t name_utf16_string[ 5 ]    = { 'T', 'e', 's', 't', 0 };
	uint16_t utf16_string_ignored[ 5 ] = { 'T', 0x200d, 'e', 's', 't' };
	libcerror_error_t *error           = NULL;
	uint32_t name_hash                 = 0;
	int result                         = 0;

	/* Test regular cases
	 */
	result = libfshfs_name_calculate_hash_utf16_string(
	          name_utf16_string,
	          4,
	          0,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x9d989383UL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters that are ignored if case folding is used
	 */
	result = libfshfs_name_calculate_hash_utf16_string(
	          utf16_string_ignored,
	          5,
	          1,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0xd19c6b23UL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_calculate_hash_utf16_string(
	          utf16_string_ignored,
	          5,
	          0,
	          &name_hash,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSHFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x78e4262cUL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_calculate_hash_utf16_string(
	          NULL,
	          4,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash_utf16_string(
	          name_utf16_string,
	          (size_t) SSIZE_MAX + 1,
	          0,
	          &name_hash,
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

	result = libfshfs_name_calculate_hash_utf16_string(
	          name_utf16_string,
	          4,
	          0,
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

/* Tests the libfshfs_name_compare function
 * Returns 1 if successful or 0 if not
 */
int fshfs_test_name_compare(
     void )
{
	uint8_t utf16be_abc[ 6 ]   = { 0, 'a', 0, 'b', 0, 'c' };
	uint8_t utf16be_ABC[ 6 ]   = { 0, 'A', 0, 'B', 0, 'C' };
	uint8_t utf16be_abd[ 6 ]   = { 0, 'a', 0, 'b', 0, 'd' };
	uint8_t utf16be_ab[ 4 ]    = { 0, 'a', 0, 'b' };
	uint8_t ascii_abc[ 3 ]     = { 'a', 'b', 'c' };
	uint8_t ascii_ABC[ 3 ]     = { 'A', 'B', 'C' };
	uint8_t utf16be_nul[ 2 ]   = { 0, 0 };
	uint8_t utf16be_e000[ 2 ]  = { 0xe0, 0x00 };
	uint8_t utf16be_1f600[ 4 ] = { 0xd8, 0x3d, 0xde, 0x00 };
	uint8_t utf16be_ffff[ 2 ]  = { 0xff, 0xff };
	uint8_t utf16be_200d[ 4 ]  = { 0, 'a', 0x20, 0x0d };
	uint8_t utf16be_a[ 2 ]     = { 0, 'a' };
	uint8_t utf16be_feff[ 8 ]  = { 0xfe, 0xff, 0, 'a', 0x20, 0x0d, 0, 'b' };
	uint8_t utf16be_ac[ 4 ]    = { 0, 'a', 0, 'c' };
	uint8_t utf16be_10400[ 4 ] = { 0xd8, 0x01, 0xdc, 0 };
	uint8_t utf16be_10428[ 4 ] = { 0xd8, 0x01, 0xdc, 0x28 };

	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test UTF-16BE comparisons
	 */
	result = libfshfs_name_compare(
	          utf16be_abc,
	          6,
	          utf16be_abc,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_abc,
	          6,
	          utf16be_ABC,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	result = libfshfs_name_compare(
	          utf16be_abc,
	          6,
	          utf16be_abd,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	result = libfshfs_name_compare(
	          utf16be_abd,
	          6,
	          utf16be_abc,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	result = libfshfs_name_compare(
	          utf16be_ab,
	          4,
	          utf16be_abc,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	result = libfshfs_name_compare(
	          utf16be_abc,
	          6,
	          utf16be_ab,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	/* Test ASCII / MacRoman codepage comparisons
	 */
	result = libfshfs_name_compare(
	          ascii_abc,
	          3,
	          ascii_ABC,
	          3,
	          LIBUNA_CODEPAGE_ASCII,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	/* Test the order of U+0, which is stored for U+2400
	 */
	result = libfshfs_name_compare(
	          utf16be_nul,
	          2,
	          utf16be_abc,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_abc,
	          6,
	          utf16be_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_nul,
	          2,
	          utf16be_abc,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the order of U+E000, U+FFFF and U+1F600, which is stored as 0xd83d 0xde00
	 */
	result = libfshfs_name_compare(
	          utf16be_e000,
	          2,
	          utf16be_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_1f600,
	          4,
	          utf16be_e000,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_e000,
	          2,
	          utf16be_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_1f600,
	          4,
	          utf16be_e000,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_1f600,
	          4,
	          utf16be_nul,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_nul,
	          2,
	          utf16be_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_ffff,
	          2,
	          utf16be_1f600,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_nul,
	          2,
	          utf16be_ffff,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters that are ignored if case folding is used
	 */
	result = libfshfs_name_compare(
	          utf16be_200d,
	          4,
	          utf16be_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_200d,
	          4,
	          utf16be_a,
	          2,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_a,
	          2,
	          utf16be_200d,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_feff,
	          8,
	          utf16be_ab,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_feff,
	          8,
	          utf16be_ac,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_ac,
	          4,
	          utf16be_feff,
	          8,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test characters of U+10000 and larger, which are not case folded
	 */
	result = libfshfs_name_compare(
	          utf16be_10400,
	          4,
	          utf16be_10428,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfshfs_name_compare(
	          utf16be_10428,
	          4,
	          utf16be_10400,
	          4,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          1,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSHFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfshfs_name_compare(
	          NULL,
	          6,
	          utf16be_abc,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_name_compare(
	          utf16be_abc,
	          6,
	          NULL,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_name_compare(
	          utf16be_abc,
	          (size_t) SSIZE_MAX + 1,
	          utf16be_abc,
	          6,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
	          &error );

	FSHFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfshfs_name_compare(
	          utf16be_abc,
	          6,
	          utf16be_abc,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_UTF16_BIG_ENDIAN,
	          0,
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
	 "libfshfs_name_case_folding_mappings",
	 fshfs_test_name_case_folding_mappings );

	FSHFS_TEST_RUN(
	 "libfshfs_name_decomposition_mappings",
	 fshfs_test_name_decomposition_mappings );

	FSHFS_TEST_RUN(
	 "libfshfs_name_is_ignored_character",
	 fshfs_test_name_is_ignored_character );

	FSHFS_TEST_RUN(
	 "libfshfs_name_compare",
	 fshfs_test_name_compare );

	FSHFS_TEST_RUN(
	 "libfshfs_name_get_utf8_string_size",
	 fshfs_test_name_get_utf8_string_size );

	FSHFS_TEST_RUN(
	 "libfshfs_name_get_utf8_string",
	 fshfs_test_name_get_utf8_string );

	FSHFS_TEST_RUN(
	 "libfshfs_name_compare_with_utf8_string",
	 fshfs_test_name_compare_with_utf8_string );

	FSHFS_TEST_RUN(
	 "libfshfs_name_get_utf16_string_size",
	 fshfs_test_name_get_utf16_string_size );

	FSHFS_TEST_RUN(
	 "libfshfs_name_get_utf16_string",
	 fshfs_test_name_get_utf16_string );

	FSHFS_TEST_RUN(
	 "libfshfs_name_compare_with_utf16_string",
	 fshfs_test_name_compare_with_utf16_string );

	FSHFS_TEST_RUN(
	 "libfshfs_name_calculate_hash",
	 fshfs_test_name_calculate_hash );

	FSHFS_TEST_RUN(
	 "libfshfs_name_calculate_hash_utf8_string",
	 fshfs_test_name_calculate_hash_utf8_string );

	FSHFS_TEST_RUN(
	 "libfshfs_name_calculate_hash_utf16_string",
	 fshfs_test_name_calculate_hash_utf16_string );

#endif /* defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSHFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

