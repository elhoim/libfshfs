/*
 * Synthetic test data generators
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

#if !defined( _FSHFS_TEST_DATA_H )
#define _FSHFS_TEST_DATA_H

#include <common.h>
#include <types.h>

#include "fshfs_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

#define FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE	( 15 * 4096 )

/* The record indexes of the files in the catalog leaf node in block 3
 */
#define FSHFS_TEST_DATA_HELLO_TXT_RECORD_INDEX		2
#define FSHFS_TEST_DATA_ZFILE_TXT_RECORD_INDEX		5

int fshfs_test_data_build_synthetic_hfsplus(
     uint8_t *image,
     size_t image_size );

size_t fshfs_test_data_get_catalog_record_data_offset(
        const uint8_t *image,
        int record_index );

int fshfs_test_data_build_btree_node(
     uint8_t *data,
     size_t data_size,
     uint8_t node_type,
     const uint8_t *first_record,
     size_t first_record_size,
     const uint8_t *second_record,
     size_t second_record_size,
     size_t *node_size );

int fshfs_test_data_write_file(
     const system_character_t *filename,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

int fshfs_test_data_write_synthetic_hfsplus_file(
     const system_character_t *filename,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSHFS_TEST_DATA_H ) */
