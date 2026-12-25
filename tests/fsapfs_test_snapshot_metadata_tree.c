/*
 * Library snapshot_metadata_tree type test program
 *
 * Copyright (C) 2018-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_libcdata.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_btree_entry.h"
#include "../libfsapfs/libfsapfs_btree_node.h"
#include "../libfsapfs/libfsapfs_io_handle.h"
#include "../libfsapfs/libfsapfs_libfcache.h"
#include "../libfsapfs/libfsapfs_snapshot_metadata.h"
#include "../libfsapfs/libfsapfs_snapshot_metadata_tree.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_snapshot_metadata_tree_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_snapshot_metadata_tree_free(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
     void )
{
	uint8_t value_data[ 8 ]        = { 0x51, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libcerror_error_t *error       = NULL;
	libfsapfs_btree_entry_t *entry = NULL;
	uint64_t sub_node_block_number = 0;
	int result                     = 0;

	/* Initialize test
	 */
	result = libfsapfs_btree_entry_initialize(
	          &entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_btree_entry_set_value_data(
	          entry,
	          value_data,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
	          entry,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "sub_node_block_number",
	 sub_node_block_number,
	 (uint64_t) 6481 );

	/* Test error cases
	 */
	result = libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
	          NULL,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
	          entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	entry->value_data_size = 40;

	result = libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
	          entry,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsapfs_btree_entry_free(
	          &entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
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
	if( entry != NULL )
	{
		libfsapfs_btree_entry_free(
		 &entry,
		 NULL );
	}
	return( 0 );
}

/* Adds a node to the node cache of a snapshot metadata tree
 * The node is a branch node with 2 entries, that contain the block number of a sub node,
 * or a leaf node without entries if both block numbers are 0
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_get_snapshots_set_node(
     libfsapfs_snapshot_metadata_tree_t *snapshot_metadata_tree,
     uint64_t block_number,
     uint64_t first_sub_node_block_number,
     uint64_t second_sub_node_block_number,
     libcerror_error_t **error )
{
	uint8_t node_data[ 256 ];

	libfsapfs_btree_node_t *node = NULL;

	if( memory_set(
	     node_data,
	     0,
	     256 ) == NULL )
	{
		return( 0 );
	}
	if( first_sub_node_block_number == 0 )
	{
		/* Node flags: is leaf node
		 */
		node_data[ 32 ] = 0x02;
	}
	else
	{
		/* Level, number of keys and entries data size
		 */
		node_data[ 34 ] = 1;
		node_data[ 36 ] = 2;
		node_data[ 42 ] = 16;

		/* Entry: 0 key data at offset 0 and value data at offset 8 from the end
		 */
		node_data[ 58 ] = 8;
		node_data[ 60 ] = 8;
		node_data[ 62 ] = 8;

		/* Entry: 1 key data at offset 8 and value data at offset 16 from the end
		 */
		node_data[ 64 ] = 8;
		node_data[ 66 ] = 8;
		node_data[ 68 ] = 16;
		node_data[ 70 ] = 8;

		/* Keys: snapshot metadata of transaction 1 and 2
		 */
		node_data[ 72 ] = 1;
		node_data[ 79 ] = 0x10;
		node_data[ 80 ] = 2;
		node_data[ 87 ] = 0x10;

		byte_stream_copy_from_uint64_little_endian(
		 &( node_data[ 248 ] ),
		 first_sub_node_block_number );

		byte_stream_copy_from_uint64_little_endian(
		 &( node_data[ 240 ] ),
		 second_sub_node_block_number );
	}
	if( libfsapfs_btree_node_initialize(
	     &node,
	     error ) != 1 )
	{
		return( 0 );
	}
	if( libfsapfs_btree_node_read_data(
	     node,
	     node_data,
	     256,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libfcache_cache_set_value_by_identifier(
	     snapshot_metadata_tree->node_cache,
	     0,
	     (off64_t) block_number,
	     0,
	     (intptr_t *) node,
	     (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_btree_node_free,
	     LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	     error ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( node != NULL )
	{
		libfsapfs_btree_node_free(
		 &node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_snapshot_metadata_tree_get_snapshots function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_get_snapshots(
     void )
{
	libcdata_array_t *snapshots                                = NULL;
	libcerror_error_t *error                                   = NULL;
	libfsapfs_io_handle_t *io_handle                           = NULL;
	libfsapfs_snapshot_metadata_tree_t *snapshot_metadata_tree = NULL;
	int result                                                 = 0;

	/* Initialize test
	 */
	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_metadata_tree_initialize(
	          &snapshot_metadata_tree,
	          io_handle,
	          NULL,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &snapshots,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_snapshot_metadata_tree_get_snapshots_set_node(
	          snapshot_metadata_tree,
	          1,
	          2,
	          3,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_snapshot_metadata_tree_get_snapshots_set_node(
	          snapshot_metadata_tree,
	          2,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_snapshot_metadata_tree_get_snapshots_set_node(
	          snapshot_metadata_tree,
	          3,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a branch node with entries that refer to different sub nodes
	 */
	result = libfsapfs_snapshot_metadata_tree_get_snapshots(
	          snapshot_metadata_tree,
	          NULL,
	          snapshots,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a branch node with entries that refer to the same sub node
	 */
	result = fsapfs_test_snapshot_metadata_tree_get_snapshots_set_node(
	          snapshot_metadata_tree,
	          1,
	          2,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_metadata_tree_get_snapshots(
	          snapshot_metadata_tree,
	          NULL,
	          snapshots,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &snapshots,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_snapshot_metadata_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_metadata_tree_free(
	          &snapshot_metadata_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_io_handle_free(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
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
	if( snapshots != NULL )
	{
		libcdata_array_free(
		 &snapshots,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_snapshot_metadata_free,
		 NULL );
	}
	if( snapshot_metadata_tree != NULL )
	{
		libfsapfs_snapshot_metadata_tree_free(
		 &snapshot_metadata_tree,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSAPFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSAPFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSAPFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSAPFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSAPFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSAPFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_initialize */

	FSAPFS_TEST_RUN(
	 "libfsapfs_snapshot_metadata_tree_free",
	 fsapfs_test_snapshot_metadata_tree_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry",
	 fsapfs_test_snapshot_metadata_tree_get_sub_node_block_number_from_entry );

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_get_root_node */

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_get_sub_node */

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_get_entry_from_node_by_identifier */

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_get_entry_by_identifier */

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier */

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_get_snapshots_from_leaf_node */

	/* TODO: add tests for libfsapfs_snapshot_metadata_tree_get_snapshots_from_branch_node */

	FSAPFS_TEST_RUN(
	 "libfsapfs_snapshot_metadata_tree_get_snapshots",
	 fsapfs_test_snapshot_metadata_tree_get_snapshots );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */
}

