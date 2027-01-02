/*
 * Library file_entry type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_extern.h"
#include "fsapfs_test_functions.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_rwlock.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_extended_attribute.h"
#include "../libfsapfs/libfsapfs_file_entry.h"

#if !defined( LIBFSAPFS_HAVE_BFIO )

LIBFSAPFS_EXTERN \
int libfsapfs_container_open_file_io_handle(
     libfsapfs_container_t *container,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsapfs_error_t **error );

#endif /* !defined( LIBFSAPFS_HAVE_BFIO ) */

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

#endif

/* Tests the libfsapfs_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_file_entry_free(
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

/* Tests error cases for libfsapfs_file_entry_* functions with NULL file_entry
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_null_arguments(
     void )
{
	uint16_t utf16_buf[ 8 ];
	uint8_t utf8_buf[ 8 ];

	libcerror_error_t *error                           = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *sub_file_entry             = NULL;
	size64_t size_64bit                                = 0;
	off64_t offset                                     = 0;
	ssize_t read_count                                 = 0;
	size_t string_size                                 = 0;
	uint64_t identifier                                = 0;
	int64_t posix_time                                 = 0;
	uint32_t value_32bit                               = 0;
	uint32_t value_32bit_2                             = 0;
	uint16_t file_mode                                 = 0;
	int count                                          = 0;
	int result                                         = 0;

	result = libfsapfs_file_entry_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_parent_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_parent_file_entry(
	          NULL,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_creation_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_modification_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_access_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_inode_change_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_added_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_links(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_owner_identifier(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_group_identifier(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_device_identifier(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_device_number(
	          NULL,
	          &value_32bit,
	          &value_32bit_2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_name(
	          NULL,
	          utf8_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_name(
	          NULL,
	          utf16_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          NULL,
	          utf8_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          NULL,
	          utf16_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          NULL,
	          0,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buf,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buf,
	          1,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_buf,
	          1,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	read_count = libfsapfs_file_entry_read_buffer(
	              NULL,
	              utf8_buf,
	              8,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );
	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              NULL,
	              utf8_buf,
	              8,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );
	offset = libfsapfs_file_entry_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_offset(
	          NULL,
	          &offset,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_size(
	          NULL,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_extents(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extent_by_index(
	          NULL,
	          0,
	          &offset,
	          &size_64bit,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	return(
	 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return(
	 0 );
}

/* Tests file entry and extended attribute getters, streams, compression,
 * device numbers, symlinks, subdirectories, and error cases on synthetic APFS image
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_synthetic(
     void )
{
	uint16_t utf16_attr_name[ 13 ]   = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 'a', 't', 't', 'r' };
	uint16_t utf16_stream_name[ 15 ] = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 's', 't', 'r', 'e', 'a', 'm' };
	uint16_t utf16_hello[ 9 ]        = { 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };
	uint16_t utf16_missing[ 7 ]      = { 'm', 'i', 's', 's', 'i', 'n', 'g' };
	uint16_t utf16_buf[ 64 ];
	uint8_t data_buf[ 64 ];
	uint8_t utf8_buf[ 64 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_file_entry_t *parent_entry               = NULL;
	libfsapfs_file_entry_t *root_entry                 = NULL;
	libfsapfs_file_entry_t *sub_entry                  = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	uint8_t *image                                     = NULL;
	size64_t extent_size                               = 0;
	size64_t size_64bit                                = 0;
	off64_t extent_offset                              = 0;
	off64_t offset                                     = 0;
	ssize_t read_count                                 = 0;
	size_t string_size                                 = 0;
	uint64_t identifier                                = 0;
	int64_t posix_time                                 = 0;
	uint32_t extent_flags                              = 0;
	uint32_t major_dev                                 = 0;
	uint32_t minor_dev                                 = 0;
	uint32_t value_32bit                               = 0;
	uint16_t file_mode                                 = 0;
	int count                                          = 0;
	int index                                          = 0;
	int result                                         = 0;

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_get_volume_by_index(
	          container,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Root directory: sub-entries, lookups, error cases
	 */
	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 6 );

	for( index = 0;
	     index < count;
	     index++ )
	{
		result = libfsapfs_file_entry_get_sub_file_entry_by_index(
		          root_entry,
		          index,
		          &sub_entry,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsapfs_file_entry_free(
		          &sub_entry,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Out-of-bounds and NULL error cases on root_entry
	 */
	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          -1,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          99,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "hello.txt",
	          9,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "missing",
	          7,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          NULL,
	          9,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "hello.txt",
	          9,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_hello,
	          9,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_missing,
	          7,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          NULL,
	          9,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_hello,
	          9,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* 2. Regular file "hello.txt": metadata, read/seek, extents, inline + stream xattrs, error cases
	 */
	result = libfsapfs_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &parent_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_parent_file_entry(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_parent_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_creation_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_access_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_inode_change_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_added_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_added_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_owner_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_group_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_file_mode(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_number_of_links(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf8_name_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf8_name(
	          file_entry,
	          utf8_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf16_name_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf16_name(
	          file_entry,
	          utf16_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Read/seek/extents + error cases on hello.txt
	 */
	read_count = libfsapfs_file_entry_read_buffer(
	              file_entry,
	              NULL,
	              13,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buf,
	              13,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 13 );

	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              NULL,
	              13,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsapfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_END,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 13 );

	offset = libfsapfs_file_entry_seek_offset(
	          file_entry,
	          -1,
	          SEEK_SET,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_offset(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_number_of_extents(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          NULL,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          NULL,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Extended attributes on hello.txt: both inline ("com.test.attr") and data stream ("com.test.stream")
	 */
	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 2 );

	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          -1,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.stream",
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          NULL,
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_stream_name,
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_missing,
	          7,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          NULL,
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exercise data-stream extended attribute "com.test.stream" thoroughly!
	 */
	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.stream",
	          15,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_extended_attribute_get_size(
	          extended_attribute,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) 16 );

	read_count = libfsapfs_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              data_buf,
	              16,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          data_buf,
	          "StreamXattrData!",
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases on extended_attribute
	 */
	result = libfsapfs_extended_attribute_get_utf8_name_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_utf8_name(
	          extended_attribute,
	          utf8_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_utf16_name_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_utf16_name(
	          extended_attribute,
	          utf16_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_offset(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          NULL,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          NULL,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          &extent_size,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_attr_name,
	          13,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 3. Compressed file "compressed.txt"
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/compressed.txt",
	          15,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) 20 );

	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buf,
	              20,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 20 );

	result = memory_compare(
	          data_buf,
	          "Compressed content!\n",
	          20 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 4. Character device "devnode"
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/devnode",
	          8,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          &minor_dev,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "major_dev",
	 major_dev,
	 (uint32_t) 3 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "minor_dev",
	 minor_dev,
	 (uint32_t) 5 );

	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          NULL,
	          &minor_dev,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 5. Empty file "empty.txt"
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/empty.txt",
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) 0 );

	read_count = libfsapfs_file_entry_read_buffer(
	              file_entry,
	              data_buf,
	              16,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	result = libfsapfs_file_entry_get_number_of_extents(
	          file_entry,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 0 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 6. Symlink "link.txt": valid + error cases
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/link.txt",
	          9,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Suppress unused warnings on helper locals
	 */
	(void) identifier;
	(void) value_32bit;
	(void) file_mode;

	/* Clean up
	 */
	result = libfsapfs_file_entry_free(
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( parent_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &parent_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Tests rwlock and memory failure error paths on file_entry and extended_attribute
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_fault_injection(
     void )
{
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	uint16_t utf16_attr[ 13 ] = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 'a', 't', 't', 'r' };
	uint16_t utf16_buf[ 64 ];
	uint8_t data_buf[ 64 ];
	uint8_t utf8_buf[ 64 ];
#endif
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) || defined( HAVE_FSAPFS_TEST_MEMORY )
	uint16_t utf16_hello[ 9 ] = { 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };
#endif

	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_file_entry_t *link_entry                 = NULL;
	libfsapfs_file_entry_t *root_entry                 = NULL;
	libfsapfs_file_entry_t *sub_entry                  = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	uint8_t *image                                     = NULL;
	int result                                         = 0;

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	size64_t size_64bit                                = 0;
	off64_t offset                                     = 0;
	size_t string_size                                 = 0;
	uint64_t identifier                                = 0;
	int64_t timestamp                                  = 0;
	uint32_t value_32bit                               = 0;
	uint32_t value_32bit_2                             = 0;
	uint16_t file_mode                                 = 0;
	int count                                          = 0;
	int mode                                           = 0;
#endif

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) || defined( HAVE_FSAPFS_TEST_MEMORY )
	int test_number                                    = 0;
#endif

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_get_volume_by_index(
	          container,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/hello.txt",
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/link.txt",
	          9,
	          &link_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.attr",
	          13,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	/* Test rdlock (mode=0), wrlock (mode=1), and unlock (mode=2) failure paths
	 */
	for( mode = 0;
	     mode < 3;
	     mode++ )
	{
		for( test_number = 0;
		     test_number < 42;
		     test_number++ )
		{
			if( mode == 0 )
			{
				fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
			}
			else if( mode == 1 )
			{
				fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;
			}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			else
			{
				fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
			}
#endif
			switch( test_number )
			{
				case 0:
					libfsapfs_file_entry_get_identifier( file_entry, &identifier, &error );
					break;
				case 1:
					libfsapfs_file_entry_get_parent_identifier( file_entry, &identifier, &error );
					break;
				case 2:
					libfsapfs_file_entry_get_parent_file_entry( file_entry, &sub_entry, &error );
					break;
				case 3:
					libfsapfs_file_entry_get_creation_time( file_entry, &timestamp, &error );
					break;
				case 4:
					libfsapfs_file_entry_get_modification_time( file_entry, &timestamp, &error );
					break;
				case 5:
					libfsapfs_file_entry_get_access_time( file_entry, &timestamp, &error );
					break;
				case 6:
					libfsapfs_file_entry_get_inode_change_time( file_entry, &timestamp, &error );
					break;
				case 7:
					libfsapfs_file_entry_get_added_time( file_entry, &timestamp, &error );
					break;
				case 8:
					libfsapfs_file_entry_get_owner_identifier( file_entry, &value_32bit, &error );
					break;
				case 9:
					libfsapfs_file_entry_get_group_identifier( file_entry, &value_32bit, &error );
					break;
				case 10:
					libfsapfs_file_entry_get_file_mode( file_entry, &file_mode, &error );
					break;
				case 11:
					libfsapfs_file_entry_get_number_of_links( file_entry, &value_32bit, &error );
					break;
				case 12:
					libfsapfs_file_entry_get_device_number( file_entry, &value_32bit, &value_32bit_2, &error );
					break;
				case 13:
					libfsapfs_file_entry_get_utf8_name_size( file_entry, &string_size, &error );
					break;
				case 14:
					libfsapfs_file_entry_get_utf8_name( file_entry, utf8_buf, 64, &error );
					break;
				case 15:
					libfsapfs_file_entry_get_utf16_name_size( file_entry, &string_size, &error );
					break;
				case 16:
					libfsapfs_file_entry_get_utf16_name( file_entry, utf16_buf, 64, &error );
					break;
				case 17:
					libfsapfs_file_entry_get_utf8_symbolic_link_target_size( link_entry, &string_size, &error );
					break;
				case 18:
					libfsapfs_file_entry_get_utf8_symbolic_link_target( link_entry, utf8_buf, 64, &error );
					break;
				case 19:
					libfsapfs_file_entry_get_utf16_symbolic_link_target_size( link_entry, &string_size, &error );
					break;
				case 20:
					libfsapfs_file_entry_get_utf16_symbolic_link_target( link_entry, utf16_buf, 64, &error );
					break;
				case 21:
					libfsapfs_file_entry_get_number_of_extended_attributes( file_entry, &count, &error );
					break;
				case 22:
					libfsapfs_file_entry_get_extended_attribute_by_index( file_entry, 0, &extended_attribute, &error );
					break;
				case 23:
					libfsapfs_file_entry_has_extended_attribute_by_utf8_name( file_entry, (uint8_t *) "com.test.attr", 13, &error );
					break;
				case 24:
					libfsapfs_file_entry_has_extended_attribute_by_utf16_name( file_entry, utf16_attr, 13, &error );
					break;
				case 25:
					libfsapfs_file_entry_get_extended_attribute_by_utf8_name( file_entry, (uint8_t *) "com.test.attr", 13, &extended_attribute, &error );
					break;
				case 26:
					libfsapfs_file_entry_get_extended_attribute_by_utf16_name( file_entry, utf16_attr, 13, &extended_attribute, &error );
					break;
				case 27:
					libfsapfs_file_entry_get_number_of_sub_file_entries( root_entry, &count, &error );
					break;
				case 28:
					libfsapfs_file_entry_get_sub_file_entry_by_index( root_entry, 0, &sub_entry, &error );
					break;
				case 29:
					libfsapfs_file_entry_get_sub_file_entry_by_utf8_name( root_entry, (uint8_t *) "hello.txt", 9, &sub_entry, &error );
					break;
				case 30:
					libfsapfs_file_entry_get_sub_file_entry_by_utf16_name( root_entry, utf16_hello, 9, &sub_entry, &error );
					break;
				case 31:
					libfsapfs_file_entry_read_buffer( file_entry, data_buf, 13, &error );
					break;
				case 32:
					libfsapfs_file_entry_read_buffer_at_offset( file_entry, data_buf, 13, 0, &error );
					break;
				case 33:
					libfsapfs_file_entry_seek_offset( file_entry, 0, SEEK_SET, &error );
					break;
				case 34:
					libfsapfs_file_entry_get_offset( file_entry, &offset, &error );
					break;
				case 35:
					libfsapfs_file_entry_get_size( file_entry, &size_64bit, &error );
					break;
				case 36:
					libfsapfs_file_entry_get_number_of_extents( file_entry, &count, &error );
					break;
				case 37:
					libfsapfs_file_entry_get_extent_by_index( file_entry, 0, &offset, &size_64bit, &value_32bit, &error );
					break;
				case 38:
					libfsapfs_extended_attribute_get_utf8_name_size( extended_attribute, &string_size, &error );
					break;
				case 39:
					libfsapfs_extended_attribute_get_utf8_name( extended_attribute, utf8_buf, 64, &error );
					break;
				case 40:
					libfsapfs_extended_attribute_get_utf16_name_size( extended_attribute, &string_size, &error );
					break;
				case 41:
					libfsapfs_extended_attribute_get_utf16_name( extended_attribute, utf16_buf, 64, &error );
					break;
			}
			fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
			fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			if( sub_entry != NULL )
			{
				libfsapfs_file_entry_free(
				 &sub_entry,
				 NULL );
			}
		}
		/* Also test extended_attribute stream rwlock failure paths
		 */
		for( test_number = 0;
		     test_number < 7;
		     test_number++ )
		{
			if( mode == 0 )
			{
				fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
			}
			else if( mode == 1 )
			{
				fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;
			}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			else
			{
				fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
			}
#endif
			switch( test_number )
			{
				case 0:
					libfsapfs_extended_attribute_read_buffer( extended_attribute, data_buf, 5, &error );
					break;
				case 1:
					libfsapfs_extended_attribute_read_buffer_at_offset( extended_attribute, data_buf, 5, 0, &error );
					break;
				case 2:
					libfsapfs_extended_attribute_seek_offset( extended_attribute, 0, SEEK_SET, &error );
					break;
				case 3:
					libfsapfs_extended_attribute_get_offset( extended_attribute, &offset, &error );
					break;
				case 4:
					libfsapfs_extended_attribute_get_size( extended_attribute, &size_64bit, &error );
					break;
				case 5:
					libfsapfs_extended_attribute_get_number_of_extents( extended_attribute, &count, &error );
					break;
				case 6:
					libfsapfs_extended_attribute_get_extent_by_index( extended_attribute, 0, &offset, &size_64bit, &value_32bit, &error );
					break;
			}
			fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
			fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) */

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test malloc failure loops on key file_entry operations
	 */
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_sub_file_entry_by_index(
		 root_entry,
		 0,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_parent_file_entry(
		 file_entry,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
		 root_entry,
		 (uint8_t *) "hello.txt",
		 9,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
		 root_entry,
		 utf16_hello,
		 9,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &link_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( link_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &link_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* The objects used by the operations on the synthetic image
 */
typedef struct fsapfs_test_file_entry_objects fsapfs_test_file_entry_objects_t;

struct fsapfs_test_file_entry_objects
{
	libbfio_handle_t *file_io_handle;
	libfsapfs_container_t *container;
	libfsapfs_volume_t *volume;
	libfsapfs_file_entry_t *root_entry;
	libfsapfs_file_entry_t *file_entry;
	libfsapfs_file_entry_t *link_entry;
	libfsapfs_file_entry_t *compressed_entry;
	libfsapfs_extended_attribute_t *extended_attribute;
	libfsapfs_snapshot_t *snapshot;
};

#define FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_OPERATIONS	77

/* The operations on an opened volume of which the functions are made to fail
 */
#define FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_FAILURE_OPERATIONS	75

/* Frees the objects used by the operations
 */
static void fsapfs_test_file_entry_objects_free(
             fsapfs_test_file_entry_objects_t *objects )
{
	if( objects->snapshot != NULL )
	{
		libfsapfs_snapshot_free(
		 &( objects->snapshot ),
		 NULL );
	}
	if( objects->extended_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &( objects->extended_attribute ),
		 NULL );
	}
	if( objects->compressed_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &( objects->compressed_entry ),
		 NULL );
	}
	if( objects->link_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &( objects->link_entry ),
		 NULL );
	}
	if( objects->file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &( objects->file_entry ),
		 NULL );
	}
	if( objects->root_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &( objects->root_entry ),
		 NULL );
	}
	if( objects->volume != NULL )
	{
		libfsapfs_volume_free(
		 &( objects->volume ),
		 NULL );
	}
	if( objects->container != NULL )
	{
		libfsapfs_container_free(
		 &( objects->container ),
		 NULL );
	}
	if( objects->file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &( objects->file_io_handle ),
		 NULL );
	}
}

/* Opens the objects used by the operations
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_entry_objects_open(
            fsapfs_test_file_entry_objects_t *objects,
            uint8_t *image,
            size_t image_size,
            libcerror_error_t **error )
{
	if( ( fsapfs_test_open_file_io_handle(
	       &( objects->file_io_handle ),
	       image,
	       image_size,
	       error ) != 1 )
	 || ( libfsapfs_container_initialize(
	       &( objects->container ),
	       error ) != 1 )
	 || ( libfsapfs_container_open_file_io_handle(
	       objects->container,
	       objects->file_io_handle,
	       LIBFSAPFS_OPEN_READ,
	       error ) != 1 )
	 || ( libfsapfs_container_get_volume_by_index(
	       objects->container,
	       0,
	       &( objects->volume ),
	       error ) != 1 )
	 || ( libfsapfs_volume_get_root_directory(
	       objects->volume,
	       &( objects->root_entry ),
	       error ) != 1 )
	 || ( libfsapfs_volume_get_file_entry_by_utf8_path(
	       objects->volume,
	       (uint8_t *) "/hello.txt",
	       10,
	       &( objects->file_entry ),
	       error ) != 1 )
	 || ( libfsapfs_volume_get_file_entry_by_utf8_path(
	       objects->volume,
	       (uint8_t *) "/link.txt",
	       9,
	       &( objects->link_entry ),
	       error ) != 1 )
	 || ( libfsapfs_volume_get_file_entry_by_utf8_path(
	       objects->volume,
	       (uint8_t *) "/compressed.txt",
	       15,
	       &( objects->compressed_entry ),
	       error ) != 1 )
	 || ( libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	       objects->file_entry,
	       (uint8_t *) "com.test.stream",
	       15,
	       &( objects->extended_attribute ),
	       error ) != 1 )
	 || ( libfsapfs_volume_get_snapshot_by_index(
	       objects->volume,
	       0,
	       &( objects->snapshot ),
	       error ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Runs an operation on the synthetic image
 * If attempts_before_fail is not NULL it is set to test_number only for the duration of the operation
 * and consumed is set to 1 if the corresponding function failed
 * Returns the result of the operation, -1 if the objects could not be opened
 */
static int fsapfs_test_file_entry_run_operation(
            int operation,
            uint8_t *image,
            size_t image_size,
            int *attempts_before_fail,
            int test_number,
            int *consumed,
            uint64_t *value,
            libcerror_error_t **error )
{
	uint16_t utf16_path[ 18 ]           = { '/', 's', 'u', 'b', 'd', 'i', 'r', '/', 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't', 0 };
	uint16_t utf16_attribute_name[ 13 ] = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 'a', 't', 't', 'r' };
	uint16_t utf16_string[ 64 ];
	uint8_t data[ 64 ];
	uint8_t utf8_string[ 64 ];
	uint8_t uuid[ 16 ];

	fsapfs_test_file_entry_objects_t objects;

	libfsapfs_extended_attribute_t *sub_attribute      = NULL;
	libfsapfs_file_entry_t *sub_entry                  = NULL;
	libfsapfs_snapshot_t *snapshot                     = NULL;
	libfsapfs_volume_t *sub_volume                     = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *compressed_entry           = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_file_entry_t *link_entry                 = NULL;
	libfsapfs_file_entry_t *root_entry                 = NULL;
	libfsapfs_snapshot_t *volume_snapshot              = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	size64_t size_value                                = 0;
	off64_t offset                                     = 0;
	ssize_t read_count                                 = 0;
	size_t string_size                                 = 0;
	uint64_t compatible_flags                          = 0;
	uint64_t identifier                                = 0;
	uint64_t incompatible_flags                        = 0;
	uint64_t read_only_flags                           = 0;
	uint32_t flags                                     = 0;
	uint32_t minor_number                              = 0;
	uint16_t file_mode                                 = 0;
	int64_t timestamp                                  = 0;
	int number_of_values                               = 0;
	int result                                         = 0;

	*consumed = 0;
	*value    = 0;

	if( ( memory_set(
	       &objects,
	       0,
	       sizeof( fsapfs_test_file_entry_objects_t ) ) == NULL )
	 || ( memory_set(
	       data,
	       0,
	       64 ) == NULL )
	 || ( memory_set(
	       utf8_string,
	       0,
	       64 ) == NULL )
	 || ( memory_set(
	       utf16_string,
	       0,
	       sizeof( uint16_t ) * 64 ) == NULL )
	 || ( memory_set(
	       uuid,
	       0,
	       16 ) == NULL ) )
	{
		return( -1 );
	}
	if( fsapfs_test_file_entry_objects_open(
	     &objects,
	     image,
	     image_size,
	     error ) != 1 )
	{
		fsapfs_test_file_entry_objects_free(
		 &objects );

		return( -1 );
	}
	container          = objects.container;
	volume             = objects.volume;
	root_entry         = objects.root_entry;
	file_entry         = objects.file_entry;
	link_entry         = objects.link_entry;
	compressed_entry   = objects.compressed_entry;
	extended_attribute = objects.extended_attribute;
	volume_snapshot    = objects.snapshot;

	if( attempts_before_fail != NULL )
	{
		*attempts_before_fail = test_number;
	}
	switch( operation )
	{
		case 0:
			result = libfsapfs_container_get_size( container, &size_value, error );
			*value  = (uint64_t) size_value;
			break;

		case 1:
			result = libfsapfs_container_get_identifier( container, uuid, 16, error );
			*value  = uuid[ 15 ];
			break;

		case 2:
			result = libfsapfs_container_get_number_of_volumes( container, &number_of_values, error );
			*value  = (uint64_t) number_of_values;
			break;

		case 3:
			result = libfsapfs_volume_get_identifier( volume, uuid, 16, error );
			*value  = uuid[ 15 ];
			break;

		case 4:
			result = libfsapfs_volume_get_utf8_name_size( volume, &string_size, error );
			*value  = string_size;
			break;

		case 5:
			result = libfsapfs_volume_get_utf8_name( volume, utf8_string, 64, error );
			*value  = utf8_string[ 0 ];
			break;

		case 6:
			result = libfsapfs_volume_get_utf16_name_size( volume, &string_size, error );
			*value  = string_size;
			break;

		case 7:
			result = libfsapfs_volume_get_utf16_name( volume, utf16_string, 64, error );
			*value  = utf16_string[ 0 ];
			break;

		case 8:
			result = libfsapfs_volume_get_features_flags( volume, &compatible_flags, &incompatible_flags, &read_only_flags, error );
			*value  = incompatible_flags;
			break;

		case 9:
			result = libfsapfs_volume_is_locked( volume, error );
			break;

		case 10:
			result = libfsapfs_volume_get_next_file_entry_identifier( volume, &identifier, error );
			*value  = identifier;
			break;

		case 11:
			result = libfsapfs_volume_get_root_directory( volume, &sub_entry, error );
			break;

		case 12:
			result = libfsapfs_volume_get_file_entry_by_identifier( volume, 16, &sub_entry, error );
			break;

		case 13:
			result = libfsapfs_volume_get_file_entry_by_identifier( volume, 99, &sub_entry, error );
			break;

		case 14:
			result = libfsapfs_volume_get_file_entry_by_utf8_path( volume, (uint8_t *) "/subdir/nested.txt", 18, &sub_entry, error );
			break;

		case 15:
			result = libfsapfs_volume_get_file_entry_by_utf16_path( volume, utf16_path, 18, &sub_entry, error );
			break;

		case 16:
			result = libfsapfs_volume_get_file_entry_by_utf8_path( volume, (uint8_t *) "/missing", 8, &sub_entry, error );
			break;

		case 17:
			result = libfsapfs_volume_get_number_of_snapshots( volume, &number_of_values, error );
			*value  = (uint64_t) number_of_values;
			break;

		case 18:
			result = libfsapfs_volume_get_snapshot_by_index( volume, 0, &snapshot, error );
			break;

		case 19:
			result = libfsapfs_file_entry_get_number_of_sub_file_entries( root_entry, &number_of_values, error );
			*value  = (uint64_t) number_of_values;
			break;

		case 20:
			result = libfsapfs_file_entry_get_sub_file_entry_by_index( root_entry, 3, &sub_entry, error );
			break;

		case 21:
			result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name( root_entry, (uint8_t *) "hello.txt", 9, &sub_entry, error );
			break;

		case 22:
			result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name( root_entry, &( utf16_path[ 8 ] ), 10, &sub_entry, error );
			break;

		case 23:
			result = libfsapfs_file_entry_get_parent_file_entry( file_entry, &sub_entry, error );
			break;

		case 24:
			result = libfsapfs_file_entry_get_utf8_name_size( file_entry, &string_size, error );
			*value  = string_size;
			break;

		case 25:
			result = libfsapfs_file_entry_get_utf8_name( file_entry, utf8_string, 64, error );
			*value  = utf8_string[ 0 ];
			break;

		case 26:
			result = libfsapfs_file_entry_get_utf16_name_size( file_entry, &string_size, error );
			*value  = string_size;
			break;

		case 27:
			result = libfsapfs_file_entry_get_utf16_name( file_entry, utf16_string, 64, error );
			*value  = utf16_string[ 0 ];
			break;

		case 28:
			result = libfsapfs_file_entry_get_size( file_entry, &size_value, error );
			*value  = (uint64_t) size_value;
			break;

		case 29:
			read_count = libfsapfs_file_entry_read_buffer( file_entry, data, 13, error );
			result     = (int) read_count;
			*value      = data[ 7 ];
			break;

		case 30:
			read_count = libfsapfs_file_entry_read_buffer_at_offset( file_entry, data, 6, 7, error );
			result     = (int) read_count;
			*value      = data[ 0 ];
			break;

		case 31:
			offset = libfsapfs_file_entry_seek_offset( file_entry, -6, SEEK_END, error );
			result = ( offset == -1 ) ? -1 : 1;
			*value  = (uint64_t) offset;
			break;

		case 32:
			result = libfsapfs_file_entry_get_offset( file_entry, &offset, error );
			*value  = (uint64_t) offset;
			break;

		case 33:
			result = libfsapfs_file_entry_get_number_of_extents( file_entry, &number_of_values, error );
			*value  = (uint64_t) number_of_values;
			break;

		case 34:
			result = libfsapfs_file_entry_get_extent_by_index( file_entry, 0, &offset, &size_value, &flags, error );
			*value  = (uint64_t) offset;
			break;

		case 35:
			result = libfsapfs_file_entry_get_number_of_extended_attributes( file_entry, &number_of_values, error );
			*value  = (uint64_t) number_of_values;
			break;

		case 36:
			result = libfsapfs_file_entry_get_extended_attribute_by_index( file_entry, 0, &sub_attribute, error );
			break;

		case 37:
			result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name( file_entry, (uint8_t *) "com.test.attr", 13, error );
			break;

		case 38:
			result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name( file_entry, utf16_attribute_name, 13, error );
			break;

		case 39:
			result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name( file_entry, (uint8_t *) "com.test.stream", 15, &sub_attribute, error );
			break;

		case 40:
			result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name( file_entry, utf16_attribute_name, 13, &sub_attribute, error );
			break;

		case 41:
			result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size( link_entry, &string_size, error );
			*value  = string_size;
			break;

		case 42:
			result = libfsapfs_file_entry_get_utf8_symbolic_link_target( link_entry, utf8_string, 64, error );
			*value  = utf8_string[ 0 ];
			break;

		case 43:
			result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size( link_entry, &string_size, error );
			*value  = string_size;
			break;

		case 44:
			result = libfsapfs_file_entry_get_utf16_symbolic_link_target( link_entry, utf16_string, 64, error );
			*value  = utf16_string[ 0 ];
			break;

		case 45:
			result = libfsapfs_file_entry_get_size( compressed_entry, &size_value, error );
			*value  = (uint64_t) size_value;
			break;

		case 46:
			result = libfsapfs_extended_attribute_get_utf8_name_size( extended_attribute, &string_size, error );
			*value  = string_size;
			break;

		case 47:
			result = libfsapfs_extended_attribute_get_utf8_name( extended_attribute, utf8_string, 64, error );
			*value  = utf8_string[ 0 ];
			break;

		case 48:
			result = libfsapfs_extended_attribute_get_utf16_name_size( extended_attribute, &string_size, error );
			*value  = string_size;
			break;

		case 49:
			result = libfsapfs_extended_attribute_get_utf16_name( extended_attribute, utf16_string, 64, error );
			*value  = utf16_string[ 0 ];
			break;

		case 50:
			read_count = libfsapfs_extended_attribute_read_buffer( extended_attribute, data, 16, error );
			result     = (int) read_count;
			*value      = data[ 0 ];
			break;

		case 51:
			read_count = libfsapfs_extended_attribute_read_buffer_at_offset( extended_attribute, data, 4, 6, error );
			result     = (int) read_count;
			*value      = data[ 0 ];
			break;

		case 52:
			offset = libfsapfs_extended_attribute_seek_offset( extended_attribute, 4, SEEK_CUR, error );
			result = ( offset == -1 ) ? -1 : 1;
			*value  = (uint64_t) offset;
			break;

		case 53:
			result = libfsapfs_extended_attribute_get_offset( extended_attribute, &offset, error );
			*value  = (uint64_t) offset;
			break;

		case 54:
			result = libfsapfs_extended_attribute_get_size( extended_attribute, &size_value, error );
			*value  = (uint64_t) size_value;
			break;

		case 55:
			result = libfsapfs_extended_attribute_get_number_of_extents( extended_attribute, &number_of_values, error );
			*value  = (uint64_t) number_of_values;
			break;

		case 56:
			result = libfsapfs_extended_attribute_get_extent_by_index( extended_attribute, 0, &offset, &size_value, &flags, error );
			*value  = (uint64_t) offset;
			break;

		case 57:
			result = libfsapfs_snapshot_get_utf8_name_size( volume_snapshot, &string_size, error );
			*value  = string_size;
			break;

		case 58:
			result = libfsapfs_snapshot_get_utf8_name( volume_snapshot, utf8_string, 64, error );
			*value  = utf8_string[ 0 ];
			break;

		case 59:
			result = libfsapfs_snapshot_get_utf16_name_size( volume_snapshot, &string_size, error );
			*value  = string_size;
			break;

		case 60:
			result = libfsapfs_snapshot_get_utf16_name( volume_snapshot, utf16_string, 64, error );
			*value  = utf16_string[ 0 ];
			break;

		case 61:
			result = libfsapfs_file_entry_get_identifier( file_entry, &identifier, error );
			*value = (uint64_t) identifier;
			break;

		case 62:
			result = libfsapfs_file_entry_get_parent_identifier( file_entry, &identifier, error );
			*value = (uint64_t) identifier;
			break;

		case 63:
			result = libfsapfs_file_entry_get_creation_time( file_entry, &timestamp, error );
			*value = (uint64_t) timestamp;
			break;

		case 64:
			result = libfsapfs_file_entry_get_modification_time( file_entry, &timestamp, error );
			*value = (uint64_t) timestamp;
			break;

		case 65:
			result = libfsapfs_file_entry_get_access_time( file_entry, &timestamp, error );
			*value = (uint64_t) timestamp;
			break;

		case 66:
			result = libfsapfs_file_entry_get_inode_change_time( file_entry, &timestamp, error );
			*value = (uint64_t) timestamp;
			break;

		case 67:
			result = libfsapfs_file_entry_get_added_time( file_entry, &timestamp, error );
			*value = (uint64_t) timestamp;
			break;

		case 68:
			result = libfsapfs_file_entry_get_owner_identifier( file_entry, &flags, error );
			*value = (uint64_t) flags;
			break;

		case 69:
			result = libfsapfs_file_entry_get_group_identifier( file_entry, &flags, error );
			*value = (uint64_t) flags;
			break;

		case 70:
			result = libfsapfs_file_entry_get_file_mode( file_entry, &file_mode, error );
			*value = (uint64_t) file_mode;
			break;

		case 71:
			result = libfsapfs_file_entry_get_number_of_links( file_entry, &flags, error );
			*value = (uint64_t) flags;
			break;

		case 72:
			result = libfsapfs_file_entry_get_device_identifier( file_entry, &flags, error );
			*value = (uint64_t) flags;
			break;

		case 73:
			result = libfsapfs_file_entry_get_device_number( file_entry, &flags, &minor_number, error );
			*value = (uint64_t) flags;
			break;

		case 74:
			result = libfsapfs_extended_attribute_get_identifier( extended_attribute, &identifier, error );
			*value = identifier;
			break;

		case 75:
			result = libfsapfs_container_get_volume_by_index( container, 0, &sub_volume, error );
			break;

		case 76:
			read_count = libfsapfs_file_entry_read_buffer_at_offset( compressed_entry, data, 20, 0, error );
			result     = (int) read_count;
			*value      = data[ 0 ];
			break;
	}
	if( attempts_before_fail != NULL )
	{
		*consumed             = ( *attempts_before_fail == -1 );
		*attempts_before_fail = -1;
	}
	if( sub_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &sub_attribute,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( snapshot != NULL )
	{
		libfsapfs_snapshot_free(
		 &snapshot,
		 NULL );
	}
	if( sub_volume != NULL )
	{
		libfsapfs_volume_free(
		 &sub_volume,
		 NULL );
	}
	fsapfs_test_file_entry_objects_free(
	 &objects );

	return( result );
}

/* Tests the functions of the container, volume, file entry, extended attribute and snapshot
 * with failing functions and damaged data
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_synthetic_failures(
     void )
{
	/* The results and values of the operations on the synthetic image without failures
	 */
	uint64_t expected_value[ FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_OPERATIONS ] = {
		65536, 16, 1, 0xaf, 11, 'T', 11, 'T', 8, 0,
		30, 0, 0, 0, 0, 0, 0, 1, 0, 6,
		0, 0, 0, 0, 10, 'h', 10, 'h', 13, 'A',
		'A', 7, 0, 1, 0x9000, 2, 0, 0, 0, 0,
		0, 10, 'h', 10, 'h', 20, 16, 'c', 16, 'c',
		'S', 'X', 4, 0, 16, 1, 0xd000, 6, 's', 6,
		's', 16, 2, 1000000000, 2000000000, 4000000000UL, 3000000000UL, 5000000000ULL, 501, 20,
		0x81a4, 2, 0, 0, 0, 0, 'C' };
	int expected_result[ FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_OPERATIONS ] = {
		1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
		1, 1, 1, 0, 1, 0, 0, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 13,
		6, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		16, 4, 1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 0, 0, 1, 1, 20 };

	int *attempts_before_fail[ 6 ];

	libcerror_error_t *error = NULL;
	uint8_t *image           = NULL;
	uint64_t value           = 0;
	size_t image_size        = 0;
	int block_index          = 0;
	int consumed             = 0;
	int function_index       = 0;
	int number_of_failures   = 0;
	int number_of_functions  = 0;
	int operation            = 0;
	int result               = 0;
	int test_number          = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_malloc_attempts_before_fail;
#if defined( OPTIMIZATION_DISABLED )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_memset_attempts_before_fail;
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_memcpy_attempts_before_fail;
#endif
#endif
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail;
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_pthread_rwlock_unlock_attempts_before_fail;
#endif
#endif
	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	for( operation = 0;
	     operation < FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_OPERATIONS;
	     operation++ )
	{
		result = fsapfs_test_file_entry_run_operation(
		          operation,
		          image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
		          NULL,
		          0,
		          &consumed,
		          &value,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result[ operation ] );

		FSAPFS_TEST_ASSERT_EQUAL_UINT64(
		 "value",
		 value,
		 expected_value[ operation ] );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases with a function failing at every call of an operation
	 */
	for( operation = 0;
	     operation < FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_FAILURE_OPERATIONS;
	     operation++ )
	{
		for( function_index = 0;
		     function_index < number_of_functions;
		     function_index++ )
		{
			for( test_number = 0;
			     test_number < 10000;
			     test_number++ )
			{
				result = fsapfs_test_file_entry_run_operation(
				          operation,
				          image,
				          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
				          attempts_before_fail[ function_index ],
				          test_number,
				          &consumed,
				          &value,
				          &error );

				if( result != -1 )
				{
					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 expected_result[ operation ] );

					FSAPFS_TEST_ASSERT_EQUAL_UINT64(
					 "value",
					 value,
					 expected_value[ operation ] );
				}
				else
				{
					FSAPFS_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );
				}
				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
				if( consumed == 0 )
				{
					break;
				}
			}
			FSAPFS_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 10000 );
		}
	}
	/* Test error cases with a damaged object type in one block and with a truncated image
	 */
	for( block_index = 0;
	     block_index < ( 2 * FSAPFS_TEST_SYNTHETIC_IMAGE_NUMBER_OF_BLOCKS );
	     block_index++ )
	{
		image_size = FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE;

		if( block_index < FSAPFS_TEST_SYNTHETIC_IMAGE_NUMBER_OF_BLOCKS )
		{
			image[ ( block_index * 4096 ) + 24 ] ^= 0xff;
		}
		else
		{
			image_size = (size_t) ( block_index - FSAPFS_TEST_SYNTHETIC_IMAGE_NUMBER_OF_BLOCKS ) * 4096 + 100;
		}
		number_of_failures = 0;

		for( operation = 0;
		     operation < FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_OPERATIONS;
		     operation++ )
		{
			result = fsapfs_test_file_entry_run_operation(
			          operation,
			          image,
			          image_size,
			          NULL,
			          0,
			          &consumed,
			          &value,
			          &error );

			if( result == -1 )
			{
				FSAPFS_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );

				number_of_failures++;
			}
			else
			{
				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 expected_result[ operation ] );
			}
		}
		if( block_index < FSAPFS_TEST_SYNTHETIC_IMAGE_NUMBER_OF_BLOCKS )
		{
			image[ ( block_index * 4096 ) + 24 ] ^= 0xff;
		}
		/* The container superblock, volume superblock and file system B-tree are needed by every operation
		 */
		if( ( block_index == 0 )
		 || ( block_index == 4 )
		 || ( block_index == 7 ) )
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "number_of_failures",
			 number_of_failures,
			 FSAPFS_TEST_FILE_ENTRY_NUMBER_OF_OPERATIONS );
		}
	}
	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Replaces the file system B-tree of the synthetic image by one with a compressed file "file"
 * with identifier 16 in the root directory, optionally with a resource fork in block 13
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_entry_build_compressed_file(
            uint8_t *image,
            uint64_t inode_flags,
            const uint8_t *decmpfs_data,
            uint16_t decmpfs_data_size,
            const uint8_t *resource_fork_data,
            uint64_t resource_fork_data_size )
{
	uint8_t key_data[ 64 ];
	uint8_t value_data[ 128 ];

	uint8_t *block        = NULL;
	uint16_t key_cursor   = 0;
	uint16_t value_cursor = 0;
	uint16_t toc_size     = 6 * 8;
	uint16_t entry_index  = 0;
	int number_of_entries = 0;

	block             = &( image[ 7 * 4096 ] );
	number_of_entries = ( resource_fork_data != NULL ) ? 6 : 4;

	if( memory_set(
	     &( block[ 56 ] ),
	     0,
	     4056 - 56 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 36 ] ),
	 (uint32_t) number_of_entries );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 42 ] ),
	 toc_size );

	/* The inodes of the root directory and the file
	 */
	for( entry_index = 0;
	     entry_index < 3;
	     entry_index++ )
	{
		memory_set(
		 key_data,
		 0,
		 64 );

		memory_set(
		 value_data,
		 0,
		 128 );

		if( entry_index == 1 )
		{
			/* The directory record of the file
			 */
			byte_stream_copy_from_uint64_little_endian(
			 key_data,
			 ( (uint64_t) 9 << 60 ) | 2 );
			byte_stream_copy_from_uint16_little_endian(
			 &( key_data[ 8 ] ),
			 (uint16_t) 5 );
			memory_copy(
			 &( key_data[ 10 ] ),
			 "file",
			 5 );
			byte_stream_copy_from_uint64_little_endian(
			 value_data,
			 (uint64_t) 16 );
			byte_stream_copy_from_uint16_little_endian(
			 &( value_data[ 16 ] ),
			 (uint16_t) 8 );

			if( fsapfs_test_synthetic_image_btree_add_var_entry(
			     block, entry_index, toc_size, &key_cursor, &value_cursor, key_data, 15, value_data, 18 ) != 1 )
			{
				return( -1 );
			}
			continue;
		}
		byte_stream_copy_from_uint64_little_endian(
		 key_data,
		 ( (uint64_t) 3 << 60 ) | ( ( entry_index == 0 ) ? 2 : 16 ) );
		byte_stream_copy_from_uint64_little_endian(
		 value_data,
		 (uint64_t) ( ( entry_index == 0 ) ? 1 : 2 ) );
		byte_stream_copy_from_uint64_little_endian(
		 &( value_data[ 48 ] ),
		 ( entry_index == 0 ) ? (uint64_t) 0 : inode_flags );
		byte_stream_copy_from_uint16_little_endian(
		 &( value_data[ 80 ] ),
		 (uint16_t) ( ( entry_index == 0 ) ? 0x41ed : 0x81a4 ) );

		if( fsapfs_test_synthetic_image_btree_add_var_entry(
		     block, entry_index, toc_size, &key_cursor, &value_cursor, key_data, 8, value_data, 92 ) != 1 )
		{
			return( -1 );
		}
	}
	/* The resource fork extended attribute, stored in data stream 22
	 */
	if( resource_fork_data != NULL )
	{
		memory_set(
		 key_data,
		 0,
		 64 );

		byte_stream_copy_from_uint64_little_endian(
		 key_data,
		 ( (uint64_t) 4 << 60 ) | 16 );
		byte_stream_copy_from_uint16_little_endian(
		 &( key_data[ 8 ] ),
		 (uint16_t) 23 );
		memory_copy(
		 &( key_data[ 10 ] ),
		 "com.apple.ResourceFork",
		 23 );

		memory_set(
		 value_data,
		 0,
		 128 );

		byte_stream_copy_from_uint16_little_endian(
		 value_data,
		 (uint16_t) 1 );
		byte_stream_copy_from_uint16_little_endian(
		 &( value_data[ 2 ] ),
		 (uint16_t) 48 );
		byte_stream_copy_from_uint64_little_endian(
		 &( value_data[ 4 ] ),
		 (uint64_t) 22 );
		byte_stream_copy_from_uint64_little_endian(
		 &( value_data[ 12 ] ),
		 resource_fork_data_size );
		byte_stream_copy_from_uint64_little_endian(
		 &( value_data[ 20 ] ),
		 (uint64_t) 4096 );

		if( fsapfs_test_synthetic_image_btree_add_var_entry(
		     block, entry_index++, toc_size, &key_cursor, &value_cursor, key_data, 33, value_data, 52 ) != 1 )
		{
			return( -1 );
		}
		if( ( memory_set(
		       &( image[ 13 * 4096 ] ),
		       0,
		       4096 ) == NULL )
		 || ( memory_copy(
		       &( image[ 13 * 4096 ] ),
		       resource_fork_data,
		       (size_t) resource_fork_data_size ) == NULL ) )
		{
			return( -1 );
		}
	}
	/* The compressed data extended attribute
	 */
	memory_set(
	 key_data,
	 0,
	 64 );

	byte_stream_copy_from_uint64_little_endian(
	 key_data,
	 ( (uint64_t) 4 << 60 ) | 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_data[ 8 ] ),
	 (uint16_t) 18 );
	memory_copy(
	 &( key_data[ 10 ] ),
	 "com.apple.decmpfs",
	 18 );

	memory_set(
	 value_data,
	 0,
	 128 );

	byte_stream_copy_from_uint16_little_endian(
	 value_data,
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( value_data[ 2 ] ),
	 decmpfs_data_size );
	memory_copy(
	 &( value_data[ 4 ] ),
	 decmpfs_data,
	 decmpfs_data_size );

	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     block, entry_index++, toc_size, &key_cursor, &value_cursor, key_data, 28, value_data, (uint16_t) ( 4 + decmpfs_data_size ) ) != 1 )
	{
		return( -1 );
	}
	/* The file extent of data stream 22
	 */
	if( resource_fork_data != NULL )
	{
		memory_set(
		 key_data,
		 0,
		 64 );

		byte_stream_copy_from_uint64_little_endian(
		 key_data,
		 ( (uint64_t) 8 << 60 ) | 22 );

		memory_set(
		 value_data,
		 0,
		 128 );

		byte_stream_copy_from_uint64_little_endian(
		 value_data,
		 (uint64_t) 4096 );
		byte_stream_copy_from_uint64_little_endian(
		 &( value_data[ 8 ] ),
		 (uint64_t) 13 );

		if( fsapfs_test_synthetic_image_btree_add_var_entry(
		     block, entry_index++, toc_size, &key_cursor, &value_cursor, key_data, 16, value_data, 24 ) != 1 )
		{
			return( -1 );
		}
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 block );

	return( 1 );
}

/* Opens the image and reads the data of the file "file"
 * Returns the number of bytes read or -1 on error
 */
static ssize_t fsapfs_test_file_entry_read_file(
                uint8_t *image,
                size64_t *size,
                uint8_t *data,
                size_t data_size,
                libcerror_error_t **error )
{
	libbfio_handle_t *file_io_handle   = NULL;
	libfsapfs_container_t *container   = NULL;
	libfsapfs_file_entry_t *file_entry = NULL;
	libfsapfs_volume_t *volume         = NULL;
	ssize_t read_count                 = -1;

	if( ( fsapfs_test_open_file_io_handle(
	       &file_io_handle,
	       image,
	       FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	       error ) == 1 )
	 && ( libfsapfs_container_initialize(
	       &container,
	       error ) == 1 )
	 && ( libfsapfs_container_open_file_io_handle(
	       container,
	       file_io_handle,
	       LIBFSAPFS_OPEN_READ,
	       error ) == 1 )
	 && ( libfsapfs_container_get_volume_by_index(
	       container,
	       0,
	       &volume,
	       error ) == 1 )
	 && ( libfsapfs_volume_get_file_entry_by_utf8_path(
	       volume,
	       (uint8_t *) "/file",
	       5,
	       &file_entry,
	       error ) == 1 )
	 && ( libfsapfs_file_entry_get_size(
	       file_entry,
	       size,
	       error ) == 1 ) )
	{
		read_count = libfsapfs_file_entry_read_buffer(
		              file_entry,
		              data,
		              data_size,
		              error );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( read_count );
}

/* Tests reading compressed files, with the compressed data in the extended attribute (inline)
 * or in the resource fork
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_compressed(
     void )
{
	/* The compression methods and the marker of data that is stored uncompressed
	 */
	uint32_t compression_methods[ 8 ] = {
		3, 7, 9, 11, 4, 8, 10, 12 };
	uint8_t markers[ 8 ] = {
		0xff, 0x06, 0xcc, 0xff, 0xff, 0x06, 0xcc, 0xff };

	/* "Compressed content!\n" as a zlib stream with a stored DEFLATE block
	 */
	uint8_t zlib_data[ 31 ] = {
		0x78, 0x01, 0x01, 0x14, 0x00, 0xeb, 0xff,
		'C', 'o', 'm', 'p', 'r', 'e', 's', 's', 'e', 'd', ' ', 'c', 'o', 'n', 't', 'e', 'n', 't', '!', '\n',
		0x52, 0x21, 0x07, 0x5c };

	uint8_t data[ 64 ];
	uint8_t decmpfs_data[ 64 ];
	uint8_t resource_fork_data[ 512 ];

	libcerror_error_t *error       = NULL;
	uint8_t *image                 = NULL;
	size64_t size                  = 0;
	size_t resource_fork_data_size = 0;
	ssize_t read_count             = 0;
	uint16_t decmpfs_data_size     = 0;
	int method_index               = 0;
	int result                     = 0;

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases, method_index 8 is the inline zlib stream
	 */
	for( method_index = 0;
	     method_index < 9;
	     method_index++ )
	{
		memory_set(
		 decmpfs_data,
		 0,
		 64 );

		memory_set(
		 resource_fork_data,
		 0,
		 512 );

		memory_copy(
		 decmpfs_data,
		 "fpmc",
		 4 );

		byte_stream_copy_from_uint32_little_endian(
		 &( decmpfs_data[ 4 ] ),
		 ( method_index < 8 ) ? compression_methods[ method_index ] : (uint32_t) 3 );
		byte_stream_copy_from_uint64_little_endian(
		 &( decmpfs_data[ 8 ] ),
		 (uint64_t) 20 );

		decmpfs_data_size       = 16;
		resource_fork_data_size = 0;

		if( method_index < 4 )
		{
			decmpfs_data[ 16 ] = markers[ method_index ];

			memory_copy(
			 &( decmpfs_data[ 17 ] ),
			 "Compressed content!\n",
			 20 );

			decmpfs_data_size = 37;
		}
		else if( method_index == 8 )
		{
			memory_copy(
			 &( decmpfs_data[ 16 ] ),
			 zlib_data,
			 31 );

			decmpfs_data_size = 47;
		}
		else if( method_index == 4 )
		{
			/* DEFLATE with a header of 256 bytes and a single block
			 */
			byte_stream_copy_from_uint32_big_endian(
			 resource_fork_data,
			 (uint32_t) 0x100 );
			byte_stream_copy_from_uint32_little_endian(
			 &( resource_fork_data[ 260 ] ),
			 (uint32_t) 1 );
			byte_stream_copy_from_uint32_little_endian(
			 &( resource_fork_data[ 264 ] ),
			 (uint32_t) 272 - 0x104 );

			resource_fork_data[ 272 ] = markers[ method_index ];

			memory_copy(
			 &( resource_fork_data[ 273 ] ),
			 "Compressed content!\n",
			 20 );

			resource_fork_data_size = 293;
		}
		else
		{
			/* LZVN, raw and LZFSE start with the block offsets
			 */
			byte_stream_copy_from_uint32_little_endian(
			 resource_fork_data,
			 (uint32_t) 8 );
			byte_stream_copy_from_uint32_little_endian(
			 &( resource_fork_data[ 4 ] ),
			 (uint32_t) 29 );

			resource_fork_data[ 8 ] = markers[ method_index ];

			memory_copy(
			 &( resource_fork_data[ 9 ] ),
			 "Compressed content!\n",
			 20 );

			resource_fork_data_size = 29;
		}
		result = fsapfs_test_file_entry_build_compressed_file(
		          image,
		          0x20,
		          decmpfs_data,
		          decmpfs_data_size,
		          ( resource_fork_data_size != 0 ) ? resource_fork_data : NULL,
		          resource_fork_data_size );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_set(
		 data,
		 0,
		 64 );

		read_count = fsapfs_test_file_entry_read_file(
		              image,
		              &size,
		              data,
		              20,
		              &error );

		FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 20 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSAPFS_TEST_ASSERT_EQUAL_UINT64(
		 "size",
		 (uint64_t) size,
		 (uint64_t) 20 );

		result = memory_compare(
		          data,
		          "Compressed content!\n",
		          20 );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	/* Test error cases: an unsupported compression method, a resource fork method without
	 * resource fork and compressed data that is too small
	 */
	for( method_index = 0;
	     method_index < 3;
	     method_index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( decmpfs_data[ 4 ] ),
		 (uint32_t) ( ( method_index == 0 ) ? 6 : 10 ) );

		result = fsapfs_test_file_entry_build_compressed_file(
		          image,
		          0x20,
		          decmpfs_data,
		          (uint16_t) ( ( method_index == 2 ) ? 8 : 16 ),
		          NULL,
		          0 );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		read_count = fsapfs_test_file_entry_read_file(
		              image,
		              &size,
		              data,
		              20,
		              &error );

		FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the file entry and extended attribute functions with values that are not in the
 * expected state
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_states(
     void )
{
	uint16_t utf16_name[ 9 ]                                    = { 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };

	fsapfs_test_file_entry_objects_t objects;

	libcerror_error_t *error                                    = NULL;
	libfsapfs_attribute_values_t *attribute_values              = NULL;
	libfsapfs_extended_attribute_t *preset_attribute            = NULL;
	libfsapfs_extended_attribute_t *sub_attribute               = NULL;
	libfsapfs_file_entry_t *preset_entry                        = NULL;
	libfsapfs_file_entry_t *sub_entry                           = NULL;
	libfsapfs_internal_extended_attribute_t *internal_attribute = NULL;
	libfsapfs_internal_file_entry_t *internal_file_entry        = NULL;
	uint8_t *image                                              = NULL;
	void *saved_pointer                                         = NULL;
	size64_t size_value                                         = 0;
	off64_t offset                                              = 0;
	uint32_t flags                                              = 0;
	int result                                                  = 0;
	int test_number                                             = 0;

	memory_set(
	 &objects,
	 0,
	 sizeof( fsapfs_test_file_entry_objects_t ) );

	preset_attribute = (libfsapfs_extended_attribute_t *) 0x12345678UL;
	preset_entry     = (libfsapfs_file_entry_t *) 0x12345678UL;

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 37;
	     test_number++ )
	{
		result = fsapfs_test_file_entry_objects_open(
		          &objects,
		          image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		switch( test_number )
		{
			case 0:
				result = libfsapfs_file_entry_get_parent_file_entry( objects.file_entry, &preset_entry, &error );
				break;

			case 1:
				result = libfsapfs_file_entry_get_sub_file_entry_by_index( objects.root_entry, 0, &preset_entry, &error );
				break;

			case 2:
				result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name( objects.root_entry, (uint8_t *) "hello.txt", 9, &preset_entry, &error );
				break;

			case 3:
				result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name( objects.root_entry, utf16_name, 9, &preset_entry, &error );
				break;

			case 4:
				result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name( objects.file_entry, (uint8_t *) "com.test.attr", 13, &preset_attribute, &error );
				break;

			case 5:
				result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name( objects.file_entry, utf16_name, 9, &preset_attribute, &error );
				break;

			case 6:
				result = libfsapfs_internal_file_entry_get_extended_attributes( NULL, &error );
				break;

			case 7:
				result = libfsapfs_internal_file_entry_get_symbolic_link_data( NULL, &error );
				break;

			case 8:
				result = libfsapfs_internal_file_entry_get_directory_entries( NULL, &error );
				break;

			case 9:
				result = libfsapfs_internal_file_entry_get_file_extents( NULL, &error );
				break;

			case 10:
				result = libfsapfs_internal_file_entry_get_data_stream( NULL, &error );
				break;

			case 11:
				result = libfsapfs_internal_file_entry_get_data_size( NULL, &error );
				break;

			case 12:
				result = libfsapfs_internal_file_entry_get_attribute_values_by_utf8_name( NULL, (uint8_t *) "com.test.attr", 13, &attribute_values, &error );
				break;

			case 13:
				result = libfsapfs_internal_file_entry_get_attribute_values_by_utf16_name( NULL, utf16_name, 9, &attribute_values, &error );
				break;

			case 14:
				result = libfsapfs_internal_extended_attribute_get_data_stream( NULL, &error );
				break;

			case 15:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->extended_attributes_array;
				internal_file_entry->extended_attributes_array = (void *) 0x12345678UL;
				result = libfsapfs_internal_file_entry_get_extended_attributes( internal_file_entry, &error );
				internal_file_entry->extended_attributes_array = saved_pointer;
				break;

			case 16:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->symbolic_link_data;
				internal_file_entry->symbolic_link_data = (void *) 0x12345678UL;
				result = libfsapfs_internal_file_entry_get_symbolic_link_data( internal_file_entry, &error );
				internal_file_entry->symbolic_link_data = saved_pointer;
				break;

			case 17:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->directory_entries;
				internal_file_entry->directory_entries = (void *) 0x12345678UL;
				result = libfsapfs_internal_file_entry_get_directory_entries( internal_file_entry, &error );
				internal_file_entry->directory_entries = saved_pointer;
				break;

			case 18:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->file_extents;
				internal_file_entry->file_extents = (void *) 0x12345678UL;
				result = libfsapfs_internal_file_entry_get_file_extents( internal_file_entry, &error );
				internal_file_entry->file_extents = saved_pointer;
				break;

			case 19:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->data_stream;
				internal_file_entry->data_stream = (void *) 0x12345678UL;
				result = libfsapfs_internal_file_entry_get_data_stream( internal_file_entry, &error );
				internal_file_entry->data_stream = saved_pointer;
				break;

			case 20:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.compressed_entry;
				saved_pointer = (void *) internal_file_entry->compressed_data_header;
				internal_file_entry->compressed_data_header = (void *) 0x12345678UL;
				result = libfsapfs_internal_file_entry_get_data_size( internal_file_entry, &error );
				internal_file_entry->compressed_data_header = saved_pointer;
				break;

			case 21:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				internal_file_entry->data_size = 1;
				result = libfsapfs_internal_file_entry_get_data_size( internal_file_entry, &error );
				internal_file_entry->data_size = (size64_t) -1;
				break;

			case 22:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->io_handle;
				internal_file_entry->io_handle = NULL;
				result = libfsapfs_internal_file_entry_get_data_stream( internal_file_entry, &error );
				internal_file_entry->io_handle = saved_pointer;
				break;

			case 23:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->io_handle;
				internal_file_entry->io_handle = NULL;
				result = libfsapfs_file_entry_get_extent_by_index( objects.file_entry, 0, &offset, &size_value, &flags, &error );
				internal_file_entry->io_handle = saved_pointer;
				break;

			case 24:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_file_entry_get_parent_file_entry( objects.file_entry, &sub_entry, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 25:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.link_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_internal_file_entry_get_extended_attributes( internal_file_entry, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 26:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.root_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_internal_file_entry_get_directory_entries( internal_file_entry, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 27:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_internal_file_entry_get_file_extents( internal_file_entry, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 28:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_internal_file_entry_get_data_stream( internal_file_entry, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 29:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.file_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_internal_file_entry_get_data_size( internal_file_entry, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 30:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.link_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_file_entry_get_extended_attribute_by_index( objects.link_entry, 0, &sub_attribute, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 31:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.link_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name( objects.link_entry, (uint8_t *) "com.test.attr", 13, &sub_attribute, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 32:
				internal_file_entry = (libfsapfs_internal_file_entry_t *) objects.link_entry;
				saved_pointer = (void *) internal_file_entry->inode;
				internal_file_entry->inode = NULL;
				result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name( objects.link_entry, utf16_name, 9, &sub_attribute, &error );
				internal_file_entry->inode = saved_pointer;
				break;

			case 33:
				result = (int) libfsapfs_extended_attribute_seek_offset( objects.extended_attribute, -1, SEEK_SET, &error );
				break;

			case 34:
				internal_attribute = (libfsapfs_internal_extended_attribute_t *) objects.extended_attribute;
				saved_pointer = (void *) internal_attribute->attribute_values;
				internal_attribute->attribute_values = NULL;
				result = libfsapfs_extended_attribute_get_size( objects.extended_attribute, &size_value, &error );
				internal_attribute->attribute_values = saved_pointer;
				break;

			case 35:
				internal_attribute = (libfsapfs_internal_extended_attribute_t *) objects.extended_attribute;
				saved_pointer = (void *) internal_attribute->io_handle;
				internal_attribute->io_handle = NULL;
				result = libfsapfs_extended_attribute_get_extent_by_index( objects.extended_attribute, 0, &offset, &size_value, &flags, &error );
				internal_attribute->io_handle = saved_pointer;
				break;

			case 36:
				internal_attribute = (libfsapfs_internal_extended_attribute_t *) objects.extended_attribute;
				saved_pointer = (void *) internal_attribute->data_stream;
				internal_attribute->data_stream = (void *) 0x12345678UL;
				result = libfsapfs_internal_extended_attribute_get_data_stream( internal_attribute, &error );
				internal_attribute->data_stream = saved_pointer;
				break;
		}
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
		FSAPFS_TEST_ASSERT_IS_NULL(
		 "sub_entry",
		 sub_entry );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "sub_attribute",
		 sub_attribute );

		fsapfs_test_file_entry_objects_free(
		 &objects );
	}
	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	fsapfs_test_file_entry_objects_free(
	 &objects );

	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

/* Looks up a file by path in the synthetic image and runs a function on the file entry
 * Returns the result of the function, -1 if the image could not be opened
 */
static int fsapfs_test_file_entry_run_variant(
            uint8_t *image,
            int operation,
            const char *path,
            uint64_t *value,
            libcerror_error_t **error )
{
	uint8_t utf8_string[ 64 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	size64_t size                                      = 0;
	size_t string_size                                 = 0;
	int result                                         = -1;

	*value = 0;

	if( ( fsapfs_test_open_file_io_handle(
	       &file_io_handle,
	       image,
	       FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	       error ) == 1 )
	 && ( libfsapfs_container_initialize(
	       &container,
	       error ) == 1 )
	 && ( libfsapfs_container_open_file_io_handle(
	       container,
	       file_io_handle,
	       LIBFSAPFS_OPEN_READ,
	       error ) == 1 )
	 && ( libfsapfs_container_get_volume_by_index(
	       container,
	       0,
	       &volume,
	       error ) == 1 ) )
	{
		result = libfsapfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          (uint8_t *) path,
		          narrow_string_length(
		           path ),
		          &file_entry,
		          error );
	}
	if( result == 1 )
	{
		switch( operation )
		{
			case 0:
				result = libfsapfs_file_entry_get_size(
				          file_entry, &size, error );
				*value = (uint64_t) size;
				break;

			case 1:
				result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
				          file_entry, &string_size, error );
				*value = (uint64_t) string_size;
				break;

			case 2:
				result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
				          file_entry, &string_size, error );
				*value = (uint64_t) string_size;
				break;

			case 3:
				result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
				          file_entry, (uint8_t *) "com.test.attr", 13, &extended_attribute, error );
				break;

			case 4:
				result = libfsapfs_file_entry_get_utf8_name(
				          file_entry, utf8_string, 64, error );
				*value = (uint64_t) utf8_string[ 0 ];
				break;
		}
	}
	if( extended_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( result );
}

/* Replaces the first occurrence of a string in the file system B-tree of the synthetic image
 */
static void fsapfs_test_file_entry_replace_string(
             uint8_t *image,
             const char *search_string,
             size_t search_size,
             const char *replacement_string,
             size_t replacement_size )
{
	size_t data_offset = 0;

	for( data_offset = 7 * 4096;
	     data_offset < ( 8 * 4096 ) - search_size;
	     data_offset++ )
	{
		if( memory_compare(
		     &( image[ data_offset ] ),
		     search_string,
		     search_size ) == 0 )
		{
			memory_copy(
			 &( image[ data_offset ] ),
			 replacement_string,
			 replacement_size );

			break;
		}
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 &( image[ 7 * 4096 ] ) );
}

/* Tests file entries of a case-insensitive volume and with names and values that are not valid
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_variants(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t *image           = NULL;
	uint64_t value           = 0;
	int result               = 0;
	int test_number          = 0;

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A name in another case is not found on a case-sensitive volume
	 */
	result = fsapfs_test_file_entry_run_variant(
	          image,
	          0,
	          "/HELLO.TXT",
	          &value,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The incompatible features flag of a case-insensitive volume
	 */
	image[ ( 4 * 4096 ) + 56 ] = 0x01;

	fsapfs_test_synthetic_image_set_block_checksum(
	 &( image[ 4 * 4096 ] ) );

	result = fsapfs_test_file_entry_run_variant(
	          image,
	          0,
	          "/HELLO.TXT",
	          &value,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "value",
	 value,
	 (uint64_t) 13 );

	/* Test cases: 0 and 1: symbolic link target that is not valid UTF-8, 2: extended attribute
	 * name that is not valid UTF-8, 3: symbolic link attribute without data
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		result = fsapfs_test_synthetic_image_build(
		          image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number < 2 )
		{
			/* The symbolic link target is an inline value of 10 bytes, preceded by its size
			 */
			fsapfs_test_file_entry_replace_string(
			 image,
			 "\x02\x00\x0a\x00hello.txt",
			 14,
			 "\x02\x00\x0a\x00\xe2\x80",
			 6 );
		}
		else if( test_number == 3 )
		{
			fsapfs_test_file_entry_replace_string(
			 image,
			 "\x02\x00\x0a\x00hello.txt",
			 14,
			 "\x02\x00\x00\x00",
			 4 );
		}
		else
		{
			fsapfs_test_file_entry_replace_string(
			 image,
			 "com.test.attr",
			 13,
			 "\xff",
			 1 );
		}
		result = fsapfs_test_file_entry_run_variant(
		          image,
		          ( test_number == 2 ) ? 3 : 1 + ( test_number % 2 ),
		          ( test_number == 2 ) ? "/hello.txt" : "/link.txt",
		          &value,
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
	}
	/* A compressed data attribute with another signature is ignored, the size is that of the inode
	 */
	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsapfs_test_file_entry_replace_string(
	 image,
	 "fpmc",
	 4,
	 "cmpx",
	 4 );

	result = fsapfs_test_file_entry_run_variant(
	          image,
	          0,
	          "/compressed.txt",
	          &value,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "value",
	 value,
	 (uint64_t) 0 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_file_entry_initialize function with invalid arguments
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_initialize_invalid_arguments(
     void )
{
	libcerror_error_t *error           = NULL;
	libfsapfs_file_entry_t *file_entry = NULL;
	int result                         = 0;

	result = libfsapfs_file_entry_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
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

	file_entry = (libfsapfs_file_entry_t *) 0x12345678UL;

	result = libfsapfs_file_entry_initialize(
	          &file_entry,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	file_entry = NULL;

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

	/* TODO: add tests for libfsapfs_file_entry_initialize
	 */

#endif

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_free",
	 fsapfs_test_file_entry_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_null_arguments",
	 fsapfs_test_file_entry_null_arguments );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_synthetic",
	 fsapfs_test_file_entry_synthetic );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_fault_injection",
	 fsapfs_test_file_entry_fault_injection );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_synthetic_failures",
	 fsapfs_test_file_entry_synthetic_failures );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_compressed",
	 fsapfs_test_file_entry_compressed );

	/* TODO: add tests for libfsapfs_file_entry_get_creation_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_modification_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_access_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_inode_change_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_owner_identifier
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_group_identifier
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_file_mode
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf8_name_size
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf8_name
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf16_name_size
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf16_name
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_number_of_sub_file_entries
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_sub_file_entry_by_index
	 */

	/* TODO: add tests for libfsapfs_file_entry_read_buffer
	 */

	/* TODO: add tests for libfsapfs_file_entry_read_buffer_at_offset
	 */

	/* TODO: add tests for libfsapfs_file_entry_seek_offset
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_offset
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_size
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_number_of_extents
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_extent_by_index
	 */

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_states",
	 fsapfs_test_file_entry_states );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_variants",
	 fsapfs_test_file_entry_variants );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_initialize_invalid_arguments",
	 fsapfs_test_file_entry_initialize_invalid_arguments );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

