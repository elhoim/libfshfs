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

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <system_string.h>
#include <types.h>

#include "fshfs_test_data.h"
#include "fshfs_test_libcerror.h"

/* Helper to write a 16-bit big-endian integer
 */
static void fshfs_test_data_write_uint16_be(
             uint8_t *buffer,
             uint16_t value )
{
	buffer[ 0 ] = (uint8_t) ( ( value >> 8 ) & 0xff );
	buffer[ 1 ] = (uint8_t) ( value & 0xff );
}

/* Helper to write a 32-bit big-endian integer
 */
static void fshfs_test_data_write_uint32_be(
             uint8_t *buffer,
             uint32_t value )
{
	buffer[ 0 ] = (uint8_t) ( ( value >> 24 ) & 0xff );
	buffer[ 1 ] = (uint8_t) ( ( value >> 16 ) & 0xff );
	buffer[ 2 ] = (uint8_t) ( ( value >> 8 ) & 0xff );
	buffer[ 3 ] = (uint8_t) ( value & 0xff );
}

/* Helper to write a 32-bit little-endian integer
 */
static void fshfs_test_data_write_uint32_le(
             uint8_t *buffer,
             uint32_t value )
{
	buffer[ 0 ] = (uint8_t) ( value & 0xff );
	buffer[ 1 ] = (uint8_t) ( ( value >> 8 ) & 0xff );
	buffer[ 2 ] = (uint8_t) ( ( value >> 16 ) & 0xff );
	buffer[ 3 ] = (uint8_t) ( ( value >> 24 ) & 0xff );
}

/* Helper to write an HFS+ fork descriptor (80 bytes) with 1 extent
 */
static void fshfs_test_data_write_fork(
             uint8_t *fork_data,
             uint64_t logical_size,
             uint32_t total_blocks,
             uint32_t start_block,
             uint32_t block_count )
{
	fshfs_test_data_write_uint32_be(
	 &( fork_data[ 0 ] ),
	 (uint32_t) ( logical_size >> 32 ) );
	fshfs_test_data_write_uint32_be(
	 &( fork_data[ 4 ] ),
	 (uint32_t) ( logical_size & 0xffffffffUL ) );
	fshfs_test_data_write_uint32_be(
	 &( fork_data[ 8 ] ),
	 4096 );
	fshfs_test_data_write_uint32_be(
	 &( fork_data[ 12 ] ),
	 total_blocks );
	fshfs_test_data_write_uint32_be(
	 &( fork_data[ 16 ] ),
	 start_block );
	fshfs_test_data_write_uint32_be(
	 &( fork_data[ 20 ] ),
	 block_count );
}

/* Helper to write an ASCII string as UTF-16BE into a buffer
 * Returns the number of bytes written
 */
static size_t fshfs_test_data_write_utf16be(
               uint8_t *buffer,
               const char *ascii_string )
{
	size_t character_index = 0;

	while( ascii_string[ character_index ] != 0 )
	{
		buffer[ character_index * 2 ]       = 0;
		buffer[ ( character_index * 2 ) + 1 ] = (uint8_t) ascii_string[ character_index ];

		character_index++;
	}
	return( character_index * 2 );
}

/* Helper to write a B-tree header node (node 0, 4096 bytes)
 */
static void fshfs_test_data_write_btree_header_node(
             uint8_t *node,
             uint16_t depth,
             uint32_t root_node,
             uint32_t data_records,
             uint32_t first_leaf,
             uint32_t last_leaf,
             uint16_t max_key_size,
             uint32_t total_nodes,
             uint8_t key_compare_type )
{
	/* Node descriptor (14 bytes)
	 */
	node[ 8 ] = 0x01;
	fshfs_test_data_write_uint16_be(
	 &( node[ 10 ] ),
	 3 );

	/* Header record at offset 14 (106 bytes)
	 */
	fshfs_test_data_write_uint16_be(
	 &( node[ 14 ] ),
	 depth );
	fshfs_test_data_write_uint32_be(
	 &( node[ 16 ] ),
	 root_node );
	fshfs_test_data_write_uint32_be(
	 &( node[ 20 ] ),
	 data_records );
	fshfs_test_data_write_uint32_be(
	 &( node[ 24 ] ),
	 first_leaf );
	fshfs_test_data_write_uint32_be(
	 &( node[ 28 ] ),
	 last_leaf );
	fshfs_test_data_write_uint16_be(
	 &( node[ 32 ] ),
	 4096 );
	fshfs_test_data_write_uint16_be(
	 &( node[ 34 ] ),
	 max_key_size );
	fshfs_test_data_write_uint32_be(
	 &( node[ 36 ] ),
	 total_nodes );
	node[ 46 ] = key_compare_type;

	/* Record offsets at end of 4096-byte node
	 */
	fshfs_test_data_write_uint16_be(
	 &( node[ 4096 - 2 ] ),
	 14 );
	fshfs_test_data_write_uint16_be(
	 &( node[ 4096 - 4 ] ),
	 120 );
	fshfs_test_data_write_uint16_be(
	 &( node[ 4096 - 6 ] ),
	 248 );
	fshfs_test_data_write_uint16_be(
	 &( node[ 4096 - 8 ] ),
	 504 );
}

/* Helper to write a catalog key (2-byte size + 4-byte parent + 2-byte char count + UTF-16BE)
 * Returns total key length in bytes
 */
static size_t fshfs_test_data_write_catalog_key(
               uint8_t *buffer,
               uint32_t parent_id,
               const char *name )
{
	size_t name_bytes = 0;
	size_t name_chars = 0;

	name_bytes = fshfs_test_data_write_utf16be(
	              &( buffer[ 8 ] ),
	              name );
	name_chars = name_bytes / 2;

	fshfs_test_data_write_uint16_be(
	 buffer,
	 (uint16_t) ( 6 + name_bytes ) );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 2 ] ),
	 parent_id );
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 6 ] ),
	 (uint16_t) name_chars );

	return( 8 + name_bytes );
}

/* Helper to write an HFS+ directory record (88 bytes)
 */
static void fshfs_test_data_write_directory_record(
             uint8_t *buffer,
             uint32_t identifier,
             uint32_t valence,
             uint32_t owner_id,
             uint32_t group_id,
             uint16_t file_mode,
             uint32_t added_time )
{
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 0 ] ),
	 0x0001 );
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 2 ] ),
	 0x0082 );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 4 ] ),
	 valence );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 8 ] ),
	 identifier );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 12 ] ),
	 0xd0000001UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 16 ] ),
	 0xd0000002UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 20 ] ),
	 0xd0000003UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 24 ] ),
	 0xd0000004UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 28 ] ),
	 0xd0000005UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 32 ] ),
	 owner_id );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 36 ] ),
	 group_id );
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 42 ] ),
	 file_mode );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 44 ] ),
	 0 );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 68 ] ),
	 added_time );
}

/* Helper to write an HFS+ file record (248 bytes)
 */
static void fshfs_test_data_write_file_record(
             uint8_t *buffer,
             uint32_t identifier,
             uint32_t owner_id,
             uint32_t group_id,
             uint16_t file_mode,
             uint32_t special_permissions,
             uint32_t added_time )
{
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 0 ] ),
	 0x0002 );
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 2 ] ),
	 0x0086 );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 8 ] ),
	 identifier );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 12 ] ),
	 0xd0000011UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 16 ] ),
	 0xd0000012UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 20 ] ),
	 0xd0000013UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 24 ] ),
	 0xd0000014UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 28 ] ),
	 0xd0000015UL );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 32 ] ),
	 owner_id );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 36 ] ),
	 group_id );
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 42 ] ),
	 file_mode );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 44 ] ),
	 special_permissions );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 68 ] ),
	 added_time );
}

/* Helper to write an HFS+ thread record
 * Returns record size in bytes
 */
static size_t fshfs_test_data_write_thread_record(
               uint8_t *buffer,
               uint16_t record_type,
               uint32_t parent_id,
               const char *name )
{
	size_t name_bytes = 0;

	name_bytes = fshfs_test_data_write_utf16be(
	              &( buffer[ 10 ] ),
	              name );

	fshfs_test_data_write_uint16_be(
	 &( buffer[ 0 ] ),
	 record_type );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 4 ] ),
	 parent_id );
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 8 ] ),
	 (uint16_t) ( name_bytes / 2 ) );

	return( 10 + name_bytes );
}

/* Helper to write an attributes B-tree key
 * Returns total key length in bytes
 */
static size_t fshfs_test_data_write_attributes_key(
               uint8_t *buffer,
               uint32_t identifier,
               const char *name )
{
	size_t name_bytes = 0;

	name_bytes = fshfs_test_data_write_utf16be(
	              &( buffer[ 14 ] ),
	              name );

	fshfs_test_data_write_uint16_be(
	 &( buffer[ 0 ] ),
	 (uint16_t) ( 12 + name_bytes ) );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 4 ] ),
	 identifier );
	fshfs_test_data_write_uint32_be(
	 &( buffer[ 8 ] ),
	 0 );
	fshfs_test_data_write_uint16_be(
	 &( buffer[ 12 ] ),
	 (uint16_t) ( name_bytes / 2 ) );

	return( 14 + name_bytes );
}

/* Builds a synthetic 15-block (61440-byte) HFS+ volume image
 * Returns 1 if successful or -1 on error
 */
int fshfs_test_data_build_synthetic_hfsplus(
     uint8_t *image,
     size_t image_size )
{
	uint8_t *block   = NULL;
	uint8_t *header  = NULL;
	size_t key_size  = 0;
	size_t offset    = 0;
	size_t rec_size  = 0;
	uint16_t rec_idx = 0;

	if( ( image == NULL )
	 || ( image_size < FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE ) )
	{
		return( -1 );
	}
	if( memory_set(
	     image,
	     0,
	     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE ) == NULL )
	{
		return( -1 );
	}
	/* Block 0: Volume header at offset 1024
	 */
	header = &( image[ 1024 ] );

	header[ 0 ] = 'H';
	header[ 1 ] = '+';
	fshfs_test_data_write_uint16_be(
	 &( header[ 2 ] ),
	 4 );
	fshfs_test_data_write_uint32_be(
	 &( header[ 40 ] ),
	 4096 );
	fshfs_test_data_write_uint32_be(
	 &( header[ 44 ] ),
	 15 );
	/* Extents file: blocks 5..7 (3 nodes)
	 */
	fshfs_test_data_write_fork(
	 &( header[ 192 ] ),
	 3 * 4096,
	 3,
	 5,
	 3 );
	/* Catalog file: blocks 1..4 (4 nodes)
	 */
	fshfs_test_data_write_fork(
	 &( header[ 272 ] ),
	 4 * 4096,
	 4,
	 1,
	 4 );
	/* Attributes file: blocks 8..10 (3 nodes)
	 */
	fshfs_test_data_write_fork(
	 &( header[ 352 ] ),
	 3 * 4096,
	 3,
	 8,
	 3 );

	/* Catalog B-tree node 0 (block 1): header node
	 */
	fshfs_test_data_write_btree_header_node(
	 &( image[ 1 * 4096 ] ),
	 2,
	 1,
	 10,
	 2,
	 3,
	 516,
	 4,
	 0xcf );

	/* Catalog B-tree node 1 (block 2): index/root node with 2 children (nodes 2 and 3)
	 */
	block      = &( image[ 2 * 4096 ] );
	block[ 8 ] = 0x00;
	block[ 9 ] = 1;
	fshfs_test_data_write_uint16_be(
	 &( block[ 10 ] ),
	 2 );

	offset = 14;
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	key_size = fshfs_test_data_write_catalog_key(
	            &( block[ offset ] ),
	            1,
	            "TestVol" );
	offset += key_size;
	fshfs_test_data_write_uint32_be(
	 &( block[ offset ] ),
	 2 );
	offset += 4;

	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );
	key_size = fshfs_test_data_write_catalog_key(
	            &( block[ offset ] ),
	            16,
	            "" );
	offset += key_size;
	fshfs_test_data_write_uint32_be(
	 &( block[ offset ] ),
	 3 );
	offset += 4;

	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 6 ] ),
	 (uint16_t) offset );

	/* Catalog B-tree node 2 (block 3): leaf node 1 with 6 records
	 */
	block = &( image[ 3 * 4096 ] );
	fshfs_test_data_write_uint32_be(
	 &( block[ 0 ] ),
	 3 );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_data_write_uint16_be(
	 &( block[ 10 ] ),
	 6 );

	offset  = 14;
	rec_idx = 0;

	/* Record 0: (1, "TestVol") -> Root directory (CNID 2)
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           1,
	           "TestVol" );
	fshfs_test_data_write_directory_record(
	 &( block[ offset ] ),
	 2,
	 4,
	 0,
	 0,
	 0x41ed,
	 0x50000001UL );
	offset += 88;
	rec_idx++;

	/* Record 1: (2, "") -> Root directory thread
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "" );
	rec_size = fshfs_test_data_write_thread_record(
	            &( block[ offset ] ),
	            0x0003,
	            1,
	            "TestVol" );
	offset += rec_size;
	rec_idx++;

	/* Record 2: (2, "hello.txt") -> Regular file (CNID 16), 4111 bytes + resource fork
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "hello.txt" );
	fshfs_test_data_write_file_record(
	 &( block[ offset ] ),
	 16,
	 501,
	 20,
	 0x81a4,
	 0,
	 0x50000002UL );
	fshfs_test_data_write_fork(
	 &( block[ offset + 88 ] ),
	 4111,
	 2,
	 11,
	 1 );
	fshfs_test_data_write_fork(
	 &( block[ offset + 168 ] ),
	 13,
	 1,
	 14,
	 1 );
	offset += 248;
	rec_idx++;

	/* Record 3: (2, "link.txt") -> Symbolic link (CNID 17), target in block 13
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "link.txt" );
	fshfs_test_data_write_file_record(
	 &( block[ offset ] ),
	 17,
	 501,
	 20,
	 0xa1ff,
	 0,
	 0x50000003UL );
	fshfs_test_data_write_fork(
	 &( block[ offset + 88 ] ),
	 10,
	 1,
	 13,
	 1 );
	offset += 248;
	rec_idx++;

	/* Record 4: (2, "subdir") -> Subdirectory (CNID 18)
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "subdir" );
	fshfs_test_data_write_directory_record(
	 &( block[ offset ] ),
	 18,
	 1,
	 501,
	 20,
	 0x41ed,
	 0x50000004UL );
	offset += 88;
	rec_idx++;

	/* Record 5: (2, "zfile.txt") -> Compressed file (CNID 19)
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           2,
	           "zfile.txt" );
	fshfs_test_data_write_file_record(
	 &( block[ offset ] ),
	 19,
	 501,
	 20,
	 0x81a4,
	 0,
	 0x50000005UL );
	offset += 248;
	rec_idx++;

	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );

	/* Catalog B-tree node 3 (block 4): leaf node 2 with 4 records
	 */
	block = &( image[ 4 * 4096 ] );
	fshfs_test_data_write_uint32_be(
	 &( block[ 4 ] ),
	 2 );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_data_write_uint16_be(
	 &( block[ 10 ] ),
	 4 );

	offset  = 14;
	rec_idx = 0;

	/* Record 0: (16, "") -> File thread for hello.txt
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           16,
	           "" );
	offset += fshfs_test_data_write_thread_record(
	           &( block[ offset ] ),
	           0x0004,
	           2,
	           "hello.txt" );
	rec_idx++;

	/* Record 1: (18, "") -> Directory thread for subdir
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           18,
	           "" );
	offset += fshfs_test_data_write_thread_record(
	           &( block[ offset ] ),
	           0x0003,
	           2,
	           "subdir" );
	rec_idx++;

	/* Record 2: (18, "nested.txt") -> Regular file (CNID 20)
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           18,
	           "nested.txt" );
	fshfs_test_data_write_file_record(
	 &( block[ offset ] ),
	 20,
	 501,
	 20,
	 0x81a4,
	 0,
	 0x50000006UL );
	fshfs_test_data_write_fork(
	 &( block[ offset + 88 ] ),
	 13,
	 1,
	 14,
	 1 );
	offset += 248;
	rec_idx++;

	/* Record 3: (20, "") -> File thread for nested.txt
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_catalog_key(
	           &( block[ offset ] ),
	           20,
	           "" );
	offset += fshfs_test_data_write_thread_record(
	           &( block[ offset ] ),
	           0x0004,
	           18,
	           "nested.txt" );
	rec_idx++;

	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );

	/* Extents overflow B-tree node 0 (block 5): header node
	 */
	fshfs_test_data_write_btree_header_node(
	 &( image[ 5 * 4096 ] ),
	 2,
	 1,
	 1,
	 2,
	 2,
	 10,
	 3,
	 0 );

	/* Extents overflow B-tree node 1 (block 6): index/root node -> leaf node 2
	 */
	block      = &( image[ 6 * 4096 ] );
	block[ 8 ] = 0x00;
	block[ 9 ] = 1;
	fshfs_test_data_write_uint16_be(
	 &( block[ 10 ] ),
	 1 );

	offset = 14;
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	fshfs_test_data_write_uint16_be(
	 &( block[ offset ] ),
	 10 );
	block[ offset + 2 ] = 0;
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 4 ] ),
	 16 );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 8 ] ),
	 1 );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 2 );
	offset += 16;
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );

	/* Extents overflow B-tree node 2 (block 7): leaf node with overflow extent for CNID 16 data fork
	 */
	block      = &( image[ 7 * 4096 ] );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_data_write_uint16_be(
	 &( block[ 10 ] ),
	 1 );

	offset = 14;
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	fshfs_test_data_write_uint16_be(
	 &( block[ offset ] ),
	 10 );
	block[ offset + 2 ] = 0;
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 4 ] ),
	 16 );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 8 ] ),
	 1 );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 12 );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 16 ] ),
	 1 );
	offset += 12 + 64;
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );

	/* Attributes B-tree node 0 (block 8): header node
	 */
	fshfs_test_data_write_btree_header_node(
	 &( image[ 8 * 4096 ] ),
	 2,
	 1,
	 3,
	 2,
	 2,
	 266,
	 3,
	 0 );

	/* Attributes B-tree node 1 (block 9): index/root node -> leaf node 2
	 */
	block      = &( image[ 9 * 4096 ] );
	block[ 8 ] = 0x00;
	block[ 9 ] = 1;
	fshfs_test_data_write_uint16_be(
	 &( block[ 10 ] ),
	 1 );

	offset = 14;
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 2 ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_attributes_key(
	           &( block[ offset ] ),
	           16,
	           "user.fork" );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset ] ),
	 2 );
	offset += 4;
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - 4 ] ),
	 (uint16_t) offset );

	/* Attributes B-tree node 2 (block 10): leaf node with 3 attribute records
	 */
	block      = &( image[ 10 * 4096 ] );
	block[ 8 ] = 0xff;
	block[ 9 ] = 0;
	fshfs_test_data_write_uint16_be(
	 &( block[ 10 ] ),
	 3 );

	offset  = 14;
	rec_idx = 0;

	/* Attr 0: (16, "user.fork") -> fork attribute pointing to block 14
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_attributes_key(
	           &( block[ offset ] ),
	           16,
	           "user.fork" );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset ] ),
	 0x00000020UL );
	fshfs_test_data_write_fork(
	 &( block[ offset + 8 ] ),
	 13,
	 1,
	 14,
	 1 );
	offset += 88;
	rec_idx++;

	/* Attr 1: (16, "user.inline") -> inline attribute "attr_val"
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_attributes_key(
	           &( block[ offset ] ),
	           16,
	           "user.inline" );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset ] ),
	 0x00000010UL );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 8 );
	if( memory_copy(
	     &( block[ offset + 16 ] ),
	     "attr_val",
	     8 ) == NULL )
	{
		return( -1 );
	}
	offset += 24;
	rec_idx++;

	/* Attr 2: (19, "com.apple.decmpfs") -> inline method 3 uncompressed "Compressed!"
	 */
	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );
	offset += fshfs_test_data_write_attributes_key(
	           &( block[ offset ] ),
	           19,
	           "com.apple.decmpfs" );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset ] ),
	 0x00000010UL );
	fshfs_test_data_write_uint32_be(
	 &( block[ offset + 12 ] ),
	 28 );
	if( memory_copy(
	     &( block[ offset + 16 ] ),
	     "fpmc",
	     4 ) == NULL )
	{
		return( -1 );
	}
	fshfs_test_data_write_uint32_le(
	 &( block[ offset + 20 ] ),
	 3 );
	fshfs_test_data_write_uint32_le(
	 &( block[ offset + 24 ] ),
	 11 );
	block[ offset + 32 ] = 0xff;
	if( memory_copy(
	     &( block[ offset + 33 ] ),
	     "Compressed!",
	     11 ) == NULL )
	{
		return( -1 );
	}
	offset += 44;
	rec_idx++;

	fshfs_test_data_write_uint16_be(
	 &( block[ 4096 - ( ( rec_idx + 1 ) * 2 ) ] ),
	 (uint16_t) offset );

	/* Block 11: hello.txt first block
	 */
	if( memory_copy(
	     &( image[ 11 * 4096 ] ),
	     "Hello, HFS+ world!",
	     18 ) == NULL )
	{
		return( -1 );
	}
	/* Block 12: hello.txt overflow block
	 */
	if( memory_copy(
	     &( image[ 12 * 4096 ] ),
	     "Overflow block!",
	     15 ) == NULL )
	{
		return( -1 );
	}
	/* Block 13: link.txt symlink target
	 */
	if( memory_copy(
	     &( image[ 13 * 4096 ] ),
	     "/hello.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	/* Block 14: resource fork / user.fork / nested.txt data
	 */
	if( memory_copy(
	     &( image[ 14 * 4096 ] ),
	     "ResourceFork!",
	     13 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Retrieves the offset of the data of a record, after its key, in the catalog leaf node in block 3
 * Returns the offset relative to the start of the image
 */
size_t fshfs_test_data_get_catalog_record_data_offset(
        const uint8_t *image,
        int record_index )
{
	size_t offset        = 0;
	size_t record_offset = 3 * 4096;

	/* The record offsets are stored in reverse order at the end of the node
	 */
	offset = record_offset + 4096 - ( 2 * ( (size_t) record_index + 1 ) );

	record_offset += ( (size_t) image[ offset ] << 8 ) | image[ offset + 1 ];

	/* The record starts with the size of the key
	 */
	record_offset += 2 + ( ( (size_t) image[ record_offset ] << 8 ) | image[ record_offset + 1 ] );

	return( record_offset );
}

/* Builds a B-tree node with 1 or 2 records
 * The node is as small as possible, since the last record extends to the record offsets
 * Returns 1 if successful or -1 on error
 */
int fshfs_test_data_build_btree_node(
     uint8_t *data,
     size_t data_size,
     uint8_t node_type,
     const uint8_t *first_record,
     size_t first_record_size,
     const uint8_t *second_record,
     size_t second_record_size,
     size_t *node_size )
{
	size_t record_offset       = 14;
	size_t safe_node_size      = 0;
	uint16_t number_of_records = 1;

	safe_node_size = 14 + first_record_size + 4;

	if( second_record != NULL )
	{
		number_of_records = 2;
		safe_node_size   += second_record_size + 2;
	}
	if( safe_node_size > data_size )
	{
		return( -1 );
	}
	if( memory_set(
	     data,
	     0,
	     data_size ) == NULL )
	{
		return( -1 );
	}
	data[ 8 ] = node_type;

	/* A leaf node has level 1
	 */
	data[ 9 ] = ( node_type == 0xff ) ? 1 : 2;

	fshfs_test_data_write_uint16_be(
	 &( data[ 10 ] ),
	 number_of_records );

	fshfs_test_data_write_uint16_be(
	 &( data[ safe_node_size - 2 ] ),
	 (uint16_t) record_offset );

	if( memory_copy(
	     &( data[ record_offset ] ),
	     first_record,
	     first_record_size ) == NULL )
	{
		return( -1 );
	}
	record_offset += first_record_size;

	fshfs_test_data_write_uint16_be(
	 &( data[ safe_node_size - 4 ] ),
	 (uint16_t) record_offset );

	if( second_record != NULL )
	{
		if( memory_copy(
		     &( data[ record_offset ] ),
		     second_record,
		     second_record_size ) == NULL )
		{
			return( -1 );
		}
		record_offset += second_record_size;

		fshfs_test_data_write_uint16_be(
		 &( data[ safe_node_size - 6 ] ),
		 (uint16_t) record_offset );
	}
	*node_size = safe_node_size;

	return( 1 );
}

/* Writes data to a file
 * Returns 1 if successful or -1 on error
 */
int fshfs_test_data_write_file(
     const system_character_t *filename,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	FILE *file_stream     = NULL;
	static char *function = "fshfs_test_data_write_file";
	size_t write_count    = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	file_stream = file_stream_open_wide(
	               filename,
	               L"wb" );
#else
	file_stream = file_stream_open(
	               filename,
	               "wb" );
#endif
	if( file_stream == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( write_count != data_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_WRITE_FAILED,
		 "%s: unable to write data.",
		 function );

		goto on_error;
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( -1 );
}

/* Writes a synthetic HFS+ volume image to a file
 * Returns 1 if successful or -1 on error
 */
int fshfs_test_data_write_synthetic_hfsplus_file(
     const system_character_t *filename,
     libcerror_error_t **error )
{
	static char *function = "fshfs_test_data_write_synthetic_hfsplus_file";
	uint8_t *image        = NULL;

	if( filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid filename.",
		 function );

		return( -1 );
	}
	image = (uint8_t *) memory_allocate(
	                     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE );

	if( image == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create image buffer.",
		 function );

		goto on_error;
	}
	if( fshfs_test_data_build_synthetic_hfsplus(
	     image,
	     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to build synthetic HFS+ image.",
		 function );

		goto on_error;
	}
	if( fshfs_test_data_write_file(
	     filename,
	     image,
	     FSHFS_TEST_DATA_SYNTHETIC_HFSPLUS_IMAGE_SIZE,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_WRITE_FAILED,
		 "%s: unable to write image to file.",
		 function );

		goto on_error;
	}
	memory_free(
	 image );

	return( 1 );

on_error:
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( -1 );
}
