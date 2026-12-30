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

int fshfs_test_data_build_synthetic_hfsplus(
     uint8_t *image,
     size_t image_size );

int fshfs_test_data_write_synthetic_hfsplus_file(
     const system_character_t *filename,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSHFS_TEST_DATA_H ) */
