/*
 * Library file_system_btree type test program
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

#include "fsapfs_test_functions.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcdata.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfdata.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_attribute_values.h"
#include "../libfsapfs/libfsapfs_btree_entry.h"
#include "../libfsapfs/libfsapfs_btree_node.h"
#include "../libfsapfs/libfsapfs_container_data_handle.h"
#include "../libfsapfs/libfsapfs_directory_record.h"
#include "../libfsapfs/libfsapfs_file_extent.h"
#include "../libfsapfs/libfsapfs_file_system_btree.h"
#include "../libfsapfs/libfsapfs_inode.h"
#include "../libfsapfs/libfsapfs_io_handle.h"
#include "../libfsapfs/libfsapfs_object_map_btree.h"

uint8_t fsapfs_test_file_system_btree_data1[ 4096 ] = {
	0xf0, 0xac, 0xe4, 0x68, 0xe9, 0xb0, 0xe2, 0x5a, 0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x0d, 0x01, 0x5b, 0x07,
	0xff, 0xff, 0x00, 0x00, 0xb8, 0x05, 0x74, 0x02, 0x19, 0x00, 0x18, 0x00, 0x90, 0x00, 0x12, 0x00,
	0x00, 0x00, 0x11, 0x00, 0x12, 0x00, 0x12, 0x00, 0x11, 0x00, 0x08, 0x00, 0x7e, 0x00, 0x6c, 0x00,
	0x39, 0x00, 0x17, 0x00, 0x16, 0x01, 0x12, 0x00, 0x31, 0x00, 0x08, 0x00, 0x04, 0x01, 0x74, 0x00,
	0x50, 0x00, 0x08, 0x00, 0x8a, 0x01, 0x74, 0x00, 0x58, 0x00, 0x1b, 0x00, 0x9c, 0x01, 0x12, 0x00,
	0x93, 0x00, 0x1d, 0x00, 0xd8, 0x02, 0x12, 0x00, 0xd0, 0x00, 0x1d, 0x00, 0x44, 0x04, 0x12, 0x00,
	0x73, 0x00, 0x08, 0x00, 0x90, 0x03, 0xa0, 0x00, 0x7b, 0x00, 0x08, 0x00, 0x14, 0x02, 0x04, 0x00,
	0x83, 0x00, 0x10, 0x00, 0x2c, 0x02, 0x18, 0x00, 0xb0, 0x00, 0x08, 0x00, 0x04, 0x05, 0xa8, 0x00,
	0xb8, 0x00, 0x08, 0x00, 0x4a, 0x02, 0x04, 0x00, 0xc0, 0x00, 0x10, 0x00, 0x46, 0x02, 0x18, 0x00,
	0xed, 0x00, 0x08, 0x00, 0x78, 0x06, 0xa8, 0x00, 0xf5, 0x00, 0x08, 0x00, 0xb6, 0x03, 0x04, 0x00,
	0xfd, 0x00, 0x10, 0x00, 0xb2, 0x03, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90,
	0x05, 0xe4, 0x71, 0xb6, 0x72, 0x6f, 0x6f, 0x74, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0c, 0x8c, 0xa6, 0xac, 0x70, 0x72, 0x69,
	0x76, 0x61, 0x74, 0x65, 0x2d, 0x64, 0x69, 0x72, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0b, 0x14, 0xbe, 0x9c, 0x2e, 0x66, 0x73,
	0x65, 0x76, 0x65, 0x6e, 0x74, 0x73, 0x64, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30,
	0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0f, 0x14, 0x12, 0x11, 0x66, 0x73, 0x65, 0x76,
	0x65, 0x6e, 0x74, 0x73, 0x64, 0x2d, 0x75, 0x75, 0x69, 0x64, 0x00, 0x11, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x30, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x11, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x90, 0x11, 0x08, 0xef, 0x5f, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x35, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30,
	0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90,
	0x11, 0xec, 0xcb, 0xd5, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x37, 0x37,
	0x37, 0x32, 0x30, 0x36, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x13, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x60, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00,
	0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x40, 0x00,
	0x04, 0x02, 0x11, 0x00, 0x08, 0x20, 0x28, 0x00, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x04, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xd0, 0x05, 0xb4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00,
	0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x48, 0x00,
	0x04, 0x02, 0x11, 0x00, 0x08, 0x20, 0x28, 0x00, 0x05, 0x00, 0x08, 0x00, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x36, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x47, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xe5, 0xa2, 0x42, 0x06,
	0x5a, 0x23, 0x52, 0x15, 0xe5, 0xa2, 0x42, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xd4, 0x69, 0x40, 0x06,
	0x5a, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00,
	0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x02, 0x00, 0x40, 0x00, 0x04, 0x02, 0x11, 0x00, 0x08, 0x20, 0x28, 0x00, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x35, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc6, 0x02, 0x18, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf3, 0x5e, 0x44, 0x06,
	0x5a, 0x23, 0x52, 0x15, 0x08, 0x00, 0x9a, 0x03, 0x7c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e,
	0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e,
	0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00,
	0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x18, 0x00, 0x04, 0x02, 0x11, 0x00, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x67, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5c, 0x04,
	0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15,
	0x40, 0xc1, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0x1b, 0xf8, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x40, 0xc1, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x38, 0x00, 0x04, 0x02, 0x0f, 0x00, 0x08, 0x20, 0x28, 0x00,
	0x66, 0x73, 0x65, 0x76, 0x65, 0x6e, 0x74, 0x73, 0x64, 0x2d, 0x75, 0x75, 0x69, 0x64, 0x00, 0x00,
	0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x02, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x08, 0x00, 0xf0, 0x02, 0x7c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23,
	0x52, 0x15, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23,
	0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00,
	0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x18, 0x00, 0x04, 0x02, 0x11, 0x00, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x37, 0x37, 0x37, 0x32, 0x30, 0x35, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x5d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15,
	0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15,
	0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x04, 0x02, 0x0f, 0x00, 0x66, 0x73, 0x65, 0x76,
	0x65, 0x6e, 0x74, 0x73, 0x64, 0x2d, 0x75, 0x75, 0x69, 0x64, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x08, 0x00, 0x02, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x0f,
	0x71, 0x56, 0x55, 0x23, 0x52, 0x15, 0xfc, 0x68, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xfc, 0x68,
	0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xc1, 0xd6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x00, 0x80,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0xc0, 0x41,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x04, 0x02,
	0x0b, 0x00, 0x2e, 0x66, 0x73, 0x65, 0x76, 0x65, 0x6e, 0x74, 0x73, 0x64, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x0f, 0x71, 0x56, 0x55, 0x23,
	0x52, 0x15, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x6b, 0x5b, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x6b, 0x5b, 0xb8, 0x12,
	0x55, 0x23, 0x52, 0x15, 0x6b, 0x5b, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x6b, 0x5b, 0xb8, 0x12,
	0x55, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xa4, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x10, 0x00, 0x04, 0x02, 0x0c, 0x00, 0x70, 0x72, 0x69, 0x76, 0x61, 0x74, 0x65, 0x2d,
	0x64, 0x69, 0x72, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x6b, 0x5b, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xda, 0x41, 0xb8, 0x12, 0x55, 0x23,
	0x52, 0x15, 0x85, 0x2b, 0x71, 0x56, 0x55, 0x23, 0x52, 0x15, 0x85, 0x2b, 0x71, 0x56, 0x55, 0x23,
	0x52, 0x15, 0xda, 0x41, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfd, 0x41, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x08, 0x00, 0x04, 0x02, 0x05, 0x00, 0x72, 0x6f,
	0x6f, 0x74, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xda, 0x41,
	0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x04, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1d, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00,
	0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_file_system_btree_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_initialize(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsapfs_file_system_btree_t *file_system_btree = NULL;
	int result                                       = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system_btree",
	 file_system_btree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "file_system_btree",
	 file_system_btree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_file_system_btree_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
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

	file_system_btree = (libfsapfs_file_system_btree_t *) 0x12345678UL;

	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          &error );

	file_system_btree = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_file_system_btree_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          0,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( file_system_btree != NULL )
			{
				libfsapfs_file_system_btree_free(
				 &file_system_btree,
				 NULL );
			}
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NULL(
			 "file_system_btree",
			 file_system_btree );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libfsapfs_file_system_btree_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          0,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( file_system_btree != NULL )
			{
				libfsapfs_file_system_btree_free(
				 &file_system_btree,
				 NULL );
			}
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NULL(
			 "file_system_btree",
			 file_system_btree );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_file_system_btree_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_file_system_btree_free(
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

/* Helper to append a variable-size B-tree entry to a 4096-byte node
 * (is_root != 0 uses footer_off = 4056; is_root == 0 uses footer_off = 4096)
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_system_btree_add_var_entry(
            uint8_t *block,
            int is_root,
            uint16_t entry_index,
            uint16_t entries_table_size,
            uint16_t *key_cursor,
            uint16_t *value_cursor,
            const uint8_t *key_data,
            uint16_t key_size,
            const uint8_t *value_data,
            uint16_t value_size )
{
	uint16_t entries_base = 56;
	uint16_t footer_off   = 0;
	uint16_t key_base     = 0;
	uint16_t key_off      = 0;
	uint16_t toc_off      = 0;
	uint16_t val_off      = 0;

	footer_off = ( is_root != 0 ) ? 4056 : 4096;
	key_base   = (uint16_t) ( entries_base + entries_table_size );
	toc_off    = (uint16_t) ( entries_base + ( entry_index * 8 ) );
	key_off    = *key_cursor;
	val_off    = (uint16_t) ( *value_cursor + value_size );

	if( memory_copy(
	     &( block[ key_base + key_off ] ),
	     key_data,
	     key_size ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     &( block[ footer_off - val_off ] ),
	     value_data,
	     value_size ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 0 ] ),
	 key_off );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 2 ] ),
	 key_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 4 ] ),
	 val_off );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 6 ] ),
	 value_size );

	*key_cursor   = (uint16_t) ( key_off + key_size );
	*value_cursor = val_off;

	return( 1 );
}

/* Builds a 5-block (20480-byte) 2-level branch+leaf File System B-tree image:
 *   Block 0: Volume OMAP B-tree root leaf mapping 0x601 -> blk 2, 0x602 -> blk 3
 *   Block 1: FS B-tree root BRANCH node (flags=0x0001, level=1, 2 branch entries):
 *            entry 0: key=(INODE, 2) -> oid=0x601 (blk 2)
 *            entry 1: key=(DENTRY, 2, "zebra.txt") -> oid=0x602 (blk 3)
 *   Block 2: FS B-tree LEAF sub-node 0 (INODE 2 "root", DENTRY 2 "alpha.txt"->16)
 *   Block 3: FS B-tree LEAF sub-node 1 (DENTRY 2 "zebra.txt"->17, INODE 16 "alpha.txt",
 *            XATTR 16 "com.test.a", FILE_EXTENT 16, INODE 17 "zebra.txt")
 *   Block 4: Corrupt block for negative tests
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_system_btree_build_branch_image(
            uint8_t *image,
            size_t image_size )
{
	uint8_t key_buf[ 64 ];
	uint8_t val_buf[ 256 ];

	uint8_t *blk          = NULL;
	uint64_t fsid_key     = 0;
	uint16_t entry_idx    = 0;
	uint16_t key_cursor   = 0;
	uint16_t value_cursor = 0;

	if( ( image == NULL )
	 || ( image_size < ( 5 * 4096 ) ) )
	{
		return( -1 );
	}
	if( memory_set(
	     image,
	     0,
	     5 * 4096 ) == NULL )
	{
		return( -1 );
	}
	/* Block 0: OMAP B-tree root leaf (maps 0x601 -> 2, 0x602 -> 3)
	 */
	blk = &( image[ 0 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000bUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0007 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 56 ] ),
	 (uint16_t) 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 58 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 60 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 62 ] ),
	 (uint16_t) 32 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 72 ] ),
	 (uint64_t) 0x601 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 80 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 88 ] ),
	 (uint64_t) 0x602 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 96 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4044 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4048 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4028 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4032 ] ),
	 (uint64_t) 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4064 ] ),
	 (uint32_t) 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4068 ] ),
	 (uint32_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 1: FS B-tree root BRANCH (object_type=0x00000002, flags=0x0001, level=1, 2 entries)
	 */
	blk          = &( image[ 1 * 4096 ] );
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x600 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x00000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000eUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0001 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 34 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );

	/* Branch entry 0: key=(INODE, 2) -> 0x601
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint64_little_endian(
	 val_buf,
	 (uint64_t) 0x601 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     1,
	     0,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     8 ) != 1 )
	{
		return( -1 );
	}
	/* Branch entry 1: key=(DENTRY, 2, "zebra.txt") -> 0x602
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "zebra.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 val_buf,
	 (uint64_t) 0x602 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     1,
	     1,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
	     val_buf,
	     8 ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 7 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 3 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 2: FS B-tree LEAF sub-node 0 (object_type=0x00000003, flags=0x0002, 2 entries)
	 */
	blk          = &( image[ 2 * 4096 ] );
	entry_idx    = 0;
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x601 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x00000003UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000eUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0002 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );

	/* Entry 0: INODE 2 ("root")
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     112 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x41ed );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 8 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 5 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "root",
	     5 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     108 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 1: DENTRY parent=2, "alpha.txt" -> 16
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "alpha.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 3: FS B-tree LEAF sub-node 1 (object_type=0x00000003, flags=0x0002, 5 entries)
	 */
	blk          = &( image[ 3 * 4096 ] );
	entry_idx    = 0;
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x602 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x00000003UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000eUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0002 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 5 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 40 );

	/* Entry 0: DENTRY parent=2, "zebra.txt" -> 17
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "zebra.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 17 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 1: INODE 16 ("alpha.txt")
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     120 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x81a4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 16 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "alpha.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     116 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 2: XATTR on inode 16: "com.test.a" = "ok"
	 */
	fsid_key = ( (uint64_t) 4 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 11 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "com.test.a",
	     11 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 2 ] ),
	 (uint16_t) 2 );
	if( memory_copy(
	     &( val_buf[ 4 ] ),
	     "ok",
	     2 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     21,
	     val_buf,
	     6 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 3: FILE_EXTENT on inode 16: logical=0, size=4096, paddr=4
	 */
	fsid_key = ( (uint64_t) 8 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint64_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint64_t) 0 );
	if( memory_set(
	     val_buf,
	     0,
	     24 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 4 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     16,
	     val_buf,
	     24 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 4: INODE 17 ("zebra.txt")
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 17;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     120 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 17 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x81a4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 16 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "zebra.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     116 ) != 1 )
	{
		return( -1 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	return( 1 );
}

/* Tests 2-level branch+leaf traversal and error cases of libfsapfs_file_system_btree
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_branch_and_leaf(
     void )
{
	uint16_t utf16_alpha[ 9 ]        = { 'a', 'l', 'p', 'h', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_zebra[ 9 ]        = { 'z', 'e', 'b', 'r', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_missing[ 7 ]      = { 'm', 'i', 's', 's', 'i', 'n', 'g' };
	uint16_t utf16_path_alpha[ 10 ]  = { '/', 'a', 'l', 'p', 'h', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_path_zebra[ 10 ]  = { '/', 'z', 'e', 'b', 'r', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_path_root[ 1 ]    = { '/' };

	libbfio_handle_t *file_io_handle                         = NULL;
	libcdata_array_t *array                                  = NULL;
	libcerror_error_t *error                                 = NULL;
	libfdata_vector_t *data_block_vector                     = NULL;
	libfsapfs_btree_entry_t *btree_entry                     = NULL;
	libfsapfs_btree_node_t *btree_node                       = NULL;
	libfsapfs_btree_node_t *root_node                        = NULL;
	libfsapfs_btree_node_t *sub_node                         = NULL;
	libfsapfs_container_data_handle_t *container_data_handle = NULL;
	libfsapfs_directory_record_t *directory_record           = NULL;
	libfsapfs_file_system_btree_t *file_system_btree         = NULL;
	libfsapfs_inode_t *inode                                 = NULL;
	libfsapfs_io_handle_t *io_handle                         = NULL;
	libfsapfs_object_map_btree_t *object_map_btree           = NULL;
	uint8_t *image                                           = NULL;
	uint64_t sub_node_block_number                           = 0;
	int count                                                = 0;
	int element_index                                        = 0;
	int result                                               = 0;

	image = (uint8_t *) memory_allocate(
	                     5 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_file_system_btree_build_branch_image(
	          image,
	          5 * 4096 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          5 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size     = 4096;
	io_handle->container_size = 5 * 4096;

	result = libfsapfs_container_data_handle_initialize(
	          &container_data_handle,
	          io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_initialize(
	          &data_block_vector,
	          4096,
	          (intptr_t *) container_data_handle,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_container_data_handle_free,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libfsapfs_container_data_handle_read_data_block,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	container_data_handle = NULL;

	result = libfdata_vector_append_segment(
	          data_block_vector,
	          &element_index,
	          0,
	          0,
	          5 * 4096,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_object_map_btree_initialize(
	          &object_map_btree,
	          io_handle,
	          data_block_vector,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          io_handle,
	          NULL,
	          data_block_vector,
	          object_map_btree,
	          1,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_root_node & get_sub_node
	 */
	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          1,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          2,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_inode_by_identifier across both leaves (2 in leaf 0, 16 & 17 in leaf 1, 99 missing)
	 */
	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          99,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_directory_entries across branch -> both leaves (should collect alpha.txt & zebra.txt)
	 */
	result = libcdata_array_initialize(
	          &array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_directory_entries(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          array,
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

	result = libcdata_array_free(
	          &array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_directory_record_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_attributes across branch -> leaf 1
	 */
	result = libcdata_array_initialize(
	          &array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_attributes(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          array,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libcdata_array_free(
	          &array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_attribute_values_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_file_extents across branch -> leaf 1
	 */
	result = libcdata_array_initialize(
	          &array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_file_extents(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          array,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libcdata_array_free(
	          &array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_inode_by_utf8_name across branch -> leaf 0, leaf 1, and missing
	 */
	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "zebra.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "missing",
	          7,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_inode_by_utf16_name across branch -> leaf 0, leaf 1, and missing
	 */
	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_zebra,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_missing,
	          7,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_inode_by_utf8_path & get_inode_by_utf16_path across branch
	 */
	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/",
	          1,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/zebra.txt",
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_root,
	          1,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_zebra,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases across functions
	 */
	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          NULL,
	          file_io_handle,
	          btree_entry,
	          1,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          1,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_root_node(
	          NULL,
	          file_io_handle,
	          1,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          4,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          0,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node(
	          NULL,
	          file_io_handle,
	          2,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          4,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          2,
	          3,
	          1,
	          &btree_node,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          NULL,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          NULL,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          &directory_record,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          &directory_record,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          1,
	          array,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Additional NULL / invalid argument tests across leaf, branch, and top-level B-tree functions
	 */
	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          NULL,
	          file_io_handle,
	          btree_entry,
	          1,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          1,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
	          file_io_handle,
	          btree_entry,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_from_node_by_identifier(
	          NULL,
	          root_node,
	          2,
	          3,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_from_node_by_identifier(
	          file_system_btree,
	          NULL,
	          2,
	          3,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_from_node_by_identifier(
	          file_system_btree,
	          root_node,
	          2,
	          3,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          3,
	          1,
	          NULL,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          3,
	          1,
	          &btree_node,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
	          NULL,
	          sub_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
	          file_system_btree,
	          NULL,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
	          file_system_btree,
	          sub_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          NULL,
	          file_io_handle,
	          root_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
	          NULL,
	          sub_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
	          file_system_btree,
	          NULL,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
	          file_system_btree,
	          sub_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          NULL,
	          file_io_handle,
	          root_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_leaf_node(
	          NULL,
	          sub_node,
	          2,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_leaf_node(
	          file_system_btree,
	          NULL,
	          2,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_leaf_node(
	          file_system_btree,
	          sub_node,
	          2,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          NULL,
	          file_io_handle,
	          root_node,
	          2,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          2,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries(
	          NULL,
	          file_io_handle,
	          2,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_leaf_node(
	          NULL,
	          sub_node,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_leaf_node(
	          file_system_btree,
	          NULL,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          3,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_attributes_from_leaf_node(
	          file_system_btree,
	          sub_node,
	          16,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          NULL,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes(
	          NULL,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_leaf_node(
	          NULL,
	          sub_node,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_leaf_node(
	          file_system_btree,
	          NULL,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_leaf_node(
	          file_system_btree,
	          sub_node,
	          16,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          NULL,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents(
	          NULL,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          NULL,
	          file_io_handle,
	          2,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	inode = (libfsapfs_inode_t *) 0x12345678UL;

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          &inode,
	          &error );

	inode = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          NULL,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          NULL,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test use_case_folding = 1 path in get_inode_by_utf8_name & get_inode_by_utf16_name
	 */
	file_system_btree->use_case_folding = 1;

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_system_btree->use_case_folding = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test malloc failures across branch/leaf lookups on fresh B-tree instances
	 */
	for( element_index = 0;
	     element_index < 15;
	     element_index++ )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          io_handle,
		          NULL,
		          data_block_vector,
		          object_map_btree,
		          1,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_inode_by_utf8_path(
		 file_system_btree,
		 file_io_handle,
		 2,
		 (uint8_t *) "/alpha.txt",
		 10,
		 1,
		 &inode,
		 &directory_record,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( inode != NULL )
		{
			libfsapfs_inode_free(
			 &inode,
			 NULL );
		}
		if( directory_record != NULL )
		{
			libfsapfs_directory_record_free(
			 &directory_record,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          io_handle,
		          NULL,
		          data_block_vector,
		          object_map_btree,
		          1,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_inode_by_utf16_path(
		 file_system_btree,
		 file_io_handle,
		 2,
		 utf16_path_alpha,
		 10,
		 1,
		 &inode,
		 &directory_record,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( inode != NULL )
		{
			libfsapfs_inode_free(
			 &inode,
			 NULL );
		}
		if( directory_record != NULL )
		{
			libfsapfs_directory_record_free(
			 &directory_record,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = libcdata_array_initialize(
		          &array,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_directory_entries(
		 file_system_btree,
		 file_io_handle,
		 2,
		 1,
		 array,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		libcdata_array_free(
		 &array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_directory_record_free,
		 NULL );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = libcdata_array_initialize(
		          &array,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_attributes(
		 file_system_btree,
		 file_io_handle,
		 16,
		 1,
		 array,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		libcdata_array_free(
		 &array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_attribute_values_free,
		 NULL );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = libcdata_array_initialize(
		          &array,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_file_extents(
		 file_system_btree,
		 file_io_handle,
		 16,
		 1,
		 array,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		libcdata_array_free(
		 &array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free,
		 NULL );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_object_map_btree_free(
	          &object_map_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_free(
	          &data_block_vector,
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
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	if( inode != NULL )
	{
		libfsapfs_inode_free(
		 &inode,
		 NULL );
	}
	if( array != NULL )
	{
		libcdata_array_free(
		 &array,
		 NULL,
		 NULL );
	}
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );
	}
	if( object_map_btree != NULL )
	{
		libfsapfs_object_map_btree_free(
		 &object_map_btree,
		 NULL );
	}
	if( data_block_vector != NULL )
	{
		libfdata_vector_free(
		 &data_block_vector,
		 NULL );
	}
	if( container_data_handle != NULL )
	{
		libfsapfs_container_data_handle_free(
		 &container_data_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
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

/* A record of the deep File System B-tree image
 */
typedef struct fsapfs_test_file_system_btree_record fsapfs_test_file_system_btree_record_t;

struct fsapfs_test_file_system_btree_record
{
	/* The leaf node index
	 */
	int leaf_index;

	/* The file system identifier
	 */
	uint64_t identifier;

	/* The data type
	 */
	uint8_t data_type;

	/* The name, of a directory record or extended attribute
	 */
	const char *name;

	/* The number: directory record file identifier or file extent logical address
	 */
	uint64_t number;
};

/* The records of the deep File System B-tree image, sorted by identifier and data type
 * The records of directory 2 and file 16 span multiple leaf and branch nodes
 */
static fsapfs_test_file_system_btree_record_t fsapfs_test_file_system_btree_records[ 18 ] = {
	{ 0, 2, 3, NULL, 0 },
	{ 0, 2, 9, "alpha", 16 },
	{ 0, 2, 9, "bravo", 17 },
	{ 1, 2, 9, "charlie", 18 },
	{ 1, 2, 9, "delta", 19 },
	{ 1, 16, 3, NULL, 0 },
	{ 1, 16, 4, "a", 0 },
	{ 2, 16, 4, "b", 0 },
	{ 2, 16, 4, "c", 0 },
	{ 2, 16, 8, NULL, 0 },
	{ 3, 16, 8, NULL, 4096 },
	{ 3, 16, 8, NULL, 8192 },
	{ 3, 17, 3, NULL, 0 },
	{ 3, 18, 3, NULL, 0 },
	{ 3, 19, 3, NULL, 0 },
	{ 3, 20, 3, NULL, 0 },
	{ 3, 21, 3, NULL, 0 },
	{ 3, 22, 3, NULL, 0 } };

/* Writes the key and value data of a record
 */
static void fsapfs_test_file_system_btree_get_record_data(
             const fsapfs_test_file_system_btree_record_t *record,
             uint8_t *key_data,
             uint16_t *key_data_size,
             uint8_t *value_data,
             uint16_t *value_data_size )
{
	size_t name_size = 0;

	memory_set(
	 key_data,
	 0,
	 32 );

	memory_set(
	 value_data,
	 0,
	 128 );

	byte_stream_copy_from_uint64_little_endian(
	 key_data,
	 ( ( (uint64_t) record->data_type ) << 60 ) | record->identifier );

	*key_data_size = 8;

	if( record->name != NULL )
	{
		name_size = narrow_string_length(
		             record->name ) + 1;

		byte_stream_copy_from_uint16_little_endian(
		 &( key_data[ 8 ] ),
		 (uint16_t) name_size );

		memory_copy(
		 &( key_data[ 10 ] ),
		 record->name,
		 name_size );

		*key_data_size = (uint16_t) ( 10 + name_size );
	}
	if( record->data_type == 3 )
	{
		/* The parent identifier and file mode of the inode
		 */
		byte_stream_copy_from_uint64_little_endian(
		 value_data,
		 (uint64_t) 2 );

		byte_stream_copy_from_uint16_little_endian(
		 &( value_data[ 80 ] ),
		 (uint16_t) 0x81a4 );

		*value_data_size = 92;
	}
	else if( record->data_type == 4 )
	{
		byte_stream_copy_from_uint16_little_endian(
		 value_data,
		 (uint16_t) 2 );

		byte_stream_copy_from_uint16_little_endian(
		 &( value_data[ 2 ] ),
		 (uint16_t) 1 );

		value_data[ 4 ] = record->name[ 0 ];

		*value_data_size = 5;
	}
	else if( record->data_type == 8 )
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( key_data[ 8 ] ),
		 record->number );

		*key_data_size = 16;

		byte_stream_copy_from_uint64_little_endian(
		 value_data,
		 (uint64_t) 4096 );

		byte_stream_copy_from_uint64_little_endian(
		 &( value_data[ 8 ] ),
		 (uint64_t) 100 + ( record->number / 4096 ) );

		*value_data_size = 24;
	}
	else
	{
		byte_stream_copy_from_uint64_little_endian(
		 value_data,
		 record->number );

		byte_stream_copy_from_uint16_little_endian(
		 &( value_data[ 16 ] ),
		 (uint16_t) 8 );

		*value_data_size = 18;
	}
}

/* Writes the header and footer of a node of the deep File System B-tree image
 */
static void fsapfs_test_file_system_btree_set_node_header(
             uint8_t *block,
             uint64_t object_identifier,
             uint16_t flags,
             uint16_t level,
             uint32_t number_of_keys )
{
	int is_root = 0;

	is_root = ( flags & 0x0001 ) != 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 8 ] ),
	 object_identifier );

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 16 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 24 ] ),
	 (uint32_t) ( is_root ? 0x00000002UL : 0x00000003UL ) );

	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 28 ] ),
	 (uint32_t) 0x0000000eUL );

	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 32 ] ),
	 flags );

	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 34 ] ),
	 level );

	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 36 ] ),
	 number_of_keys );

	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 42 ] ),
	 (uint16_t) ( number_of_keys * 8 ) );

	if( is_root != 0 )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( block[ 4060 ] ),
		 (uint32_t) 4096 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 block );
}

/* Builds an 8-block image with a 3-level File System B-tree:
 *   Block 0: Volume object map B-tree root leaf, identifiers 0x602 - 0x607 => blocks 2 - 7
 *   Block 1: File system B-tree root node
 *   Blocks 2 - 3: branch nodes
 *   Blocks 4 - 7: leaf nodes
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_system_btree_build_deep_image(
            uint8_t *image )
{
	uint8_t key_data[ 32 ];
	uint8_t value_data[ 128 ];
	int first_record_index[ 4 ] = { -1, -1, -1, -1 };

	uint8_t *block           = NULL;
	uint16_t key_cursor      = 0;
	uint16_t key_data_size   = 0;
	uint16_t value_cursor    = 0;
	uint16_t value_data_size = 0;
	int block_index          = 0;
	int child_index          = 0;
	int entry_index          = 0;
	int leaf_index           = 0;
	int number_of_entries    = 0;
	int record_index         = 0;

	if( memory_set(
	     image,
	     0,
	     8 * 4096 ) == NULL )
	{
		return( -1 );
	}
	/* The volume object map B-tree root leaf node
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image[ 8 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image[ 28 ] ),
	 (uint32_t) 0x0000000bUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( image[ 32 ] ),
	 (uint16_t) 0x0007 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image[ 36 ] ),
	 (uint32_t) 6 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image[ 42 ] ),
	 (uint16_t) 24 );

	for( entry_index = 0;
	     entry_index < 6;
	     entry_index++ )
	{
		byte_stream_copy_from_uint16_little_endian(
		 &( image[ 56 + ( entry_index * 4 ) ] ),
		 (uint16_t) ( entry_index * 16 ) );
		byte_stream_copy_from_uint16_little_endian(
		 &( image[ 58 + ( entry_index * 4 ) ] ),
		 (uint16_t) ( ( entry_index + 1 ) * 16 ) );
		byte_stream_copy_from_uint64_little_endian(
		 &( image[ 80 + ( entry_index * 16 ) ] ),
		 (uint64_t) 0x602 + entry_index );
		byte_stream_copy_from_uint64_little_endian(
		 &( image[ 88 + ( entry_index * 16 ) ] ),
		 (uint64_t) 1 );
		byte_stream_copy_from_uint32_little_endian(
		 &( image[ 4056 - ( ( entry_index + 1 ) * 16 ) + 4 ] ),
		 (uint32_t) 4096 );
		byte_stream_copy_from_uint64_little_endian(
		 &( image[ 4056 - ( ( entry_index + 1 ) * 16 ) + 8 ] ),
		 (uint64_t) 2 + entry_index );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( image[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image[ 4064 ] ),
	 (uint32_t) 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image[ 4068 ] ),
	 (uint32_t) 16 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 image );

	/* The leaf nodes
	 */
	for( leaf_index = 0;
	     leaf_index < 4;
	     leaf_index++ )
	{
		block             = &( image[ ( 4 + leaf_index ) * 4096 ] );
		key_cursor        = 0;
		value_cursor      = 0;
		entry_index       = 0;
		number_of_entries = 0;

		for( record_index = 0;
		     record_index < 18;
		     record_index++ )
		{
			if( fsapfs_test_file_system_btree_records[ record_index ].leaf_index == leaf_index )
			{
				if( first_record_index[ leaf_index ] == -1 )
				{
					first_record_index[ leaf_index ] = record_index;
				}
				number_of_entries++;
			}
		}
		for( record_index = first_record_index[ leaf_index ];
		     entry_index < number_of_entries;
		     record_index++ )
		{
			fsapfs_test_file_system_btree_get_record_data(
			 &( fsapfs_test_file_system_btree_records[ record_index ] ),
			 key_data,
			 &key_data_size,
			 value_data,
			 &value_data_size );

			if( fsapfs_test_file_system_btree_add_var_entry(
			     block,
			     0,
			     (uint16_t) entry_index++,
			     (uint16_t) ( number_of_entries * 8 ),
			     &key_cursor,
			     &value_cursor,
			     key_data,
			     key_data_size,
			     value_data,
			     value_data_size ) != 1 )
			{
				return( -1 );
			}
		}
		fsapfs_test_file_system_btree_set_node_header(
		 block,
		 (uint64_t) 0x604 + leaf_index,
		 0x0002,
		 0,
		 (uint32_t) number_of_entries );
	}
	/* The root and branch nodes, block 1 refers to blocks 2 and 3, which refer to the leaf nodes
	 */
	for( block_index = 1;
	     block_index < 4;
	     block_index++ )
	{
		block        = &( image[ block_index * 4096 ] );
		key_cursor   = 0;
		value_cursor = 0;

		for( entry_index = 0;
		     entry_index < 2;
		     entry_index++ )
		{
			if( block_index == 1 )
			{
				child_index  = 2 + entry_index;
				record_index = first_record_index[ entry_index * 2 ];
			}
			else
			{
				child_index  = ( block_index * 2 ) + entry_index;
				record_index = first_record_index[ child_index - 4 ];
			}
			fsapfs_test_file_system_btree_get_record_data(
			 &( fsapfs_test_file_system_btree_records[ record_index ] ),
			 key_data,
			 &key_data_size,
			 value_data,
			 &value_data_size );

			byte_stream_copy_from_uint64_little_endian(
			 value_data,
			 (uint64_t) 0x600 + child_index );

			if( fsapfs_test_file_system_btree_add_var_entry(
			     block,
			     block_index == 1,
			     (uint16_t) entry_index,
			     16,
			     &key_cursor,
			     &value_cursor,
			     key_data,
			     key_data_size,
			     value_data,
			     8 ) != 1 )
			{
				return( -1 );
			}
		}
		fsapfs_test_file_system_btree_set_node_header(
		 block,
		 (uint64_t) 0x600 + block_index,
		 (uint16_t) ( block_index == 1 ? 0x0001 : 0x0000 ),
		 (uint16_t) ( block_index == 1 ? 2 : 1 ),
		 2 );
	}
	return( 1 );
}

#define FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_OPERATIONS	14

/* Runs a lookup in the deep File System B-tree image
 * The value is set to the number of values found or the identifier of the inode
 * Returns the result of the lookup function
 */
static int fsapfs_test_file_system_btree_run_lookup(
            int operation,
            libfsapfs_file_system_btree_t *file_system_btree,
            libbfio_handle_t *file_io_handle,
            uint64_t *value,
            libcerror_error_t **error )
{
	uint16_t utf16_name[ 7 ] = { 'c', 'h', 'a', 'r', 'l', 'i', 'e' };
	uint16_t utf16_path[ 8 ] = { '/', 'c', 'h', 'a', 'r', 'l', 'i' , 'e' };

	libcdata_array_t *array                        = NULL;
	libfsapfs_directory_record_t *directory_record = NULL;
	libfsapfs_inode_t *inode                       = NULL;
	uint64_t identifier                            = 0;
	int number_of_entries                          = 0;
	int result                                     = 0;

	*value = 0;

	if( operation < 3 )
	{
		if( libcdata_array_initialize(
		     &array,
		     0,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	switch( operation )
	{
		case 0:
			result = libfsapfs_file_system_btree_get_directory_entries(
			          file_system_btree, file_io_handle, 2, 1, array, error );
			break;

		case 1:
			result = libfsapfs_file_system_btree_get_attributes(
			          file_system_btree, file_io_handle, 16, 1, array, error );
			break;

		case 2:
			result = libfsapfs_file_system_btree_get_file_extents(
			          file_system_btree, file_io_handle, 16, 1, array, error );
			break;

		case 3:
			result = libfsapfs_file_system_btree_get_inode_by_identifier(
			          file_system_btree, file_io_handle, 2, 1, &inode, error );
			break;

		case 4:
			result = libfsapfs_file_system_btree_get_inode_by_identifier(
			          file_system_btree, file_io_handle, 16, 1, &inode, error );
			break;

		case 5:
			result = libfsapfs_file_system_btree_get_inode_by_identifier(
			          file_system_btree, file_io_handle, 22, 1, &inode, error );
			break;

		case 6:
			result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
			          file_system_btree, file_io_handle, 2, (uint8_t *) "alpha", 5, 1, &inode, &directory_record, error );
			break;

		case 7:
			result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
			          file_system_btree, file_io_handle, 2, (uint8_t *) "charlie", 7, 1, &inode, &directory_record, error );
			break;

		case 8:
			result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
			          file_system_btree, file_io_handle, 2, utf16_name, 7, 1, &inode, &directory_record, error );
			break;

		case 9:
			result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
			          file_system_btree, file_io_handle, 2, (uint8_t *) "/charlie", 8, 1, &inode, &directory_record, error );
			break;

		case 10:
			result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
			          file_system_btree, file_io_handle, 2, utf16_path, 8, 1, &inode, &directory_record, error );
			break;

		case 11:
			result = libfsapfs_file_system_btree_get_inode_by_identifier(
			          file_system_btree, file_io_handle, 99, 1, &inode, error );
			break;

		case 12:
			result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
			          file_system_btree, file_io_handle, 2, (uint8_t *) "echo", 4, 1, &inode, &directory_record, error );
			break;

		case 13:
			result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
			          file_system_btree, file_io_handle, 2, (uint8_t *) "/echo", 5, 1, &inode, &directory_record, error );
			break;
	}
	if( array != NULL )
	{
		if( libcdata_array_get_number_of_entries(
		     array,
		     &number_of_entries,
		     NULL ) == 1 )
		{
			*value = (uint64_t) number_of_entries;
		}
		libcdata_array_free(
		 &array,
		 ( operation == 0 ) ? (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_directory_record_free :
		 ( operation == 1 ) ? (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_attribute_values_free :
		                      (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free,
		 NULL );
	}
	if( inode != NULL )
	{
		if( libfsapfs_inode_get_identifier(
		     inode,
		     &identifier,
		     NULL ) == 1 )
		{
			*value = identifier;
		}
		libfsapfs_inode_free(
		 &inode,
		 NULL );
	}
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	return( result );
}

/* Runs a lookup in the deep File System B-tree image on a new B-tree instance, so that nothing is cached
 * If attempts_before_fail is not NULL it is set to test_number only for the duration of the lookup
 * and consumed is set to 1 if the corresponding function failed
 * The value is set to the number of values found or the identifier of the inode
 * Returns the result of the lookup function
 */
static int fsapfs_test_file_system_btree_run_operation(
            int operation,
            libfsapfs_io_handle_t *io_handle,
            libbfio_handle_t *file_io_handle,
            libfdata_vector_t *data_block_vector,
            int *attempts_before_fail,
            int test_number,
            int *consumed,
            uint64_t *value,
            libcerror_error_t **error )
{
	libfsapfs_file_system_btree_t *file_system_btree = NULL;
	libfsapfs_object_map_btree_t *object_map_btree   = NULL;
	int result                                       = 0;

	*consumed = 0;
	*value    = 0;

	if( libfsapfs_object_map_btree_initialize(
	     &object_map_btree,
	     io_handle,
	     data_block_vector,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libfsapfs_file_system_btree_initialize(
	     &file_system_btree,
	     io_handle,
	     NULL,
	     data_block_vector,
	     object_map_btree,
	     1,
	     0,
	     error ) != 1 )
	{
		libfsapfs_object_map_btree_free(
		 &object_map_btree,
		 NULL );

		return( -1 );
	}
	if( attempts_before_fail != NULL )
	{
		*attempts_before_fail = test_number;
	}
	result = fsapfs_test_file_system_btree_run_lookup(
	          operation,
	          file_system_btree,
	          file_io_handle,
	          value,
	          error );

	if( attempts_before_fail != NULL )
	{
		*consumed             = ( *attempts_before_fail == -1 );
		*attempts_before_fail = -1;
	}
	libfsapfs_file_system_btree_free(
	 &file_system_btree,
	 NULL );
	libfsapfs_object_map_btree_free(
	 &object_map_btree,
	 NULL );

	return( result );
}

/* Creates a data block vector of an image of which the size is a multiple of 4096
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_system_btree_initialize_data_block_vector(
            libfdata_vector_t **data_block_vector,
            libfsapfs_io_handle_t *io_handle,
            size64_t image_size,
            libcerror_error_t **error )
{
	libfsapfs_container_data_handle_t *container_data_handle = NULL;
	int element_index                                        = 0;

	if( libfsapfs_container_data_handle_initialize(
	     &container_data_handle,
	     io_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libfdata_vector_initialize(
	     data_block_vector,
	     4096,
	     (intptr_t *) container_data_handle,
	     (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_container_data_handle_free,
	     NULL,
	     (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libfsapfs_container_data_handle_read_data_block,
	     NULL,
	     LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	     error ) != 1 )
	{
		libfsapfs_container_data_handle_free(
		 &container_data_handle,
		 NULL );

		return( -1 );
	}
	/* The data block vector manages the container data handle
	 */
	return( libfdata_vector_append_segment(
	         *data_block_vector,
	         &element_index,
	         0,
	         0,
	         image_size,
	         0,
	         error ) );
}

/* Tests lookups in a 3-level File System B-tree, with damaged nodes and failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_deep_tree(
     void )
{
	uint64_t expected_value[ FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_OPERATIONS ] = {
		4, 3, 3, 2, 16, 22, 16, 18, 18, 18, 18, 0, 0, 0 };
	int expected_result[ FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_OPERATIONS ] = {
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 };

	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libfdata_vector_t *data_block_vector = NULL;
	libfsapfs_io_handle_t *io_handle     = NULL;
	uint8_t *image                       = NULL;
	uint64_t value                       = 0;
	int block_index                      = 0;
	int consumed                         = 0;
	int number_of_failures               = 0;
	int operation                        = 0;
	int result                           = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int *attempts_before_fail[ 3 ];

	int function_index      = 0;
	int number_of_functions = 0;
	int test_number         = 0;
#endif

	image = (uint8_t *) memory_allocate(
	                     8 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_file_system_btree_build_deep_image(
	          image );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          8 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size     = 4096;
	io_handle->container_size = 8 * 4096;

	result = fsapfs_test_file_system_btree_initialize_data_block_vector(
	          &data_block_vector,
	          io_handle,
	          8 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	for( operation = 0;
	     operation < FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_OPERATIONS;
	     operation++ )
	{
		result = fsapfs_test_file_system_btree_run_operation(
		          operation,
		          io_handle,
		          file_io_handle,
		          data_block_vector,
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
	/* Test error cases with a damaged node, where a lookup that does not need the node still succeeds
	 */
	for( block_index = 0;
	     block_index < 8;
	     block_index++ )
	{
		image[ ( block_index * 4096 ) + 24 ] ^= 0xff;

		number_of_failures = 0;

		for( operation = 0;
		     operation < FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_OPERATIONS;
		     operation++ )
		{
			/* The data block vector caches the blocks that were read
			 */
			result = fsapfs_test_file_system_btree_run_operation(
			          operation,
			          io_handle,
			          file_io_handle,
			          data_block_vector,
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

				FSAPFS_TEST_ASSERT_EQUAL_UINT64(
				 "value",
				 value,
				 expected_value[ operation ] );
			}
		}
		image[ ( block_index * 4096 ) + 24 ] ^= 0xff;

		/* The object map and root nodes are needed by every lookup
		 */
		if( block_index < 2 )
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "number_of_failures",
			 number_of_failures,
			 FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_OPERATIONS );
		}
		else
		{
			FSAPFS_TEST_ASSERT_GREATER_THAN_INT(
			 "number_of_failures",
			 number_of_failures,
			 0 );
		}
	}
#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test error cases with a memory function failing at every call of a lookup
	 */
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_malloc_attempts_before_fail;
#if defined( OPTIMIZATION_DISABLED )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_memset_attempts_before_fail;
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_memcpy_attempts_before_fail;
#endif
	for( operation = 0;
	     operation < FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_OPERATIONS;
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
				result = fsapfs_test_file_system_btree_run_operation(
				          operation,
				          io_handle,
				          file_io_handle,
				          data_block_vector,
				          attempts_before_fail[ function_index ],
				          test_number,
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
				}
				else
				{
					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 expected_result[ operation ] );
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

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 expected_result[ operation ] );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */
	/* Clean up
	 */
	result = libfdata_vector_free(
	          &data_block_vector,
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
	if( data_block_vector != NULL )
	{
		libfdata_vector_free(
		 &data_block_vector,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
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

#define FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_NODE_FUNCTIONS	11

/* Runs a function that reads a File System B-tree node
 * Returns the result of the function
 */
static int fsapfs_test_file_system_btree_run_node_function(
            int function_index,
            libfsapfs_file_system_btree_t *file_system_btree,
            libbfio_handle_t *file_io_handle,
            libfsapfs_btree_node_t *node,
            libcerror_error_t **error )
{
	uint16_t utf16_name[ 7 ]                       = { 'c', 'h', 'a', 'r', 'l', 'i', 'e' };

	libcdata_array_t *array                        = NULL;
	libfsapfs_btree_entry_t *btree_entry           = NULL;
	libfsapfs_directory_record_t *directory_record = NULL;
	int result                                     = 0;

	if( libcdata_array_initialize(
	     &array,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	switch( function_index )
	{
		case 0:
			result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
			          file_system_btree, node, 2, (uint8_t *) "charlie", 7, 0, &directory_record, error );
			break;

		case 1:
			result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
			          file_system_btree, node, 2, utf16_name, 7, 0, &directory_record, error );
			break;

		case 2:
			result = libfsapfs_file_system_btree_get_directory_entries_from_leaf_node(
			          file_system_btree, node, 2, array, error );
			break;

		case 3:
			result = libfsapfs_file_system_btree_get_attributes_from_leaf_node(
			          file_system_btree, node, 16, array, error );
			break;

		case 4:
			result = libfsapfs_file_system_btree_get_file_extents_from_leaf_node(
			          file_system_btree, node, 16, array, error );
			break;

		case 5:
			result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
			          file_system_btree, file_io_handle, node, 2, (uint8_t *) "charlie", 7, 0, 1, &directory_record, 0, error );
			break;

		case 6:
			result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
			          file_system_btree, file_io_handle, node, 2, utf16_name, 7, 0, 1, &directory_record, 0, error );
			break;

		case 7:
			result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
			          file_system_btree, file_io_handle, node, 2, 1, array, 0, error );
			break;

		case 8:
			result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
			          file_system_btree, file_io_handle, node, 16, 1, array, 0, error );
			break;

		case 9:
			result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
			          file_system_btree, file_io_handle, node, 16, 1, array, 0, error );
			break;

		case 10:
			result = libfsapfs_file_system_btree_get_entry_from_node_by_identifier(
			          file_system_btree, node, 16, 3, &btree_entry, error );
			break;
	}
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	/* The array can contain different types of values
	 */
	libcdata_array_free(
	 &array,
	 ( ( function_index == 3 ) || ( function_index == 8 ) ) ? (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_attribute_values_free :
	 ( ( function_index == 4 ) || ( function_index == 9 ) ) ? (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free :
	                                                          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_directory_record_free,
	 NULL );

	return( result );
}

/* Tests the functions that read File System B-tree nodes with damaged nodes
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_damaged_nodes(
     void )
{
	libfsapfs_btree_entry_t *entries[ 8 ];
	libfsapfs_btree_entry_t saved_entries[ 8 ];

	/* The block of the node passed to each function
	 */
	int node_block_numbers[ FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_NODE_FUNCTIONS ] = {
		5, 5, 5, 5, 6, 1, 1, 1, 1, 1, 5 };

	/* Values in the root node (block 1) and a sub node (block 4) that are not supported:
	 * object type, object subtype, flags, footer node size, key size and value size
	 */
	int damaged_offsets[ 9 ] = {
		1 * 4096 + 24, 1 * 4096 + 28, 1 * 4096 + 32, 1 * 4096 + 4060, 1 * 4096 + 4064, 1 * 4096 + 4068,
		4 * 4096 + 24, 4 * 4096 + 28, 4 * 4096 + 32 };
	uint8_t damaged_values[ 9 ] = {
		0x09, 0x09, 0x0a, 0x01, 0x01, 0x01,
		0x09, 0x09, 0x0b };

	libbfio_handle_t *file_io_handle                 = NULL;
	libcdata_array_t *entries_array                  = NULL;
	libcerror_error_t *error                         = NULL;
	libfdata_vector_t *data_block_vector             = NULL;
	libfsapfs_btree_node_header_t *node_header       = NULL;
	libfsapfs_btree_node_t *node                     = NULL;
	libfsapfs_btree_node_t *root_node                = NULL;
	libfsapfs_file_system_btree_t *file_system_btree = NULL;
	libfsapfs_io_handle_t *io_handle                 = NULL;
	libfsapfs_object_map_btree_t *object_map_btree   = NULL;
	uint8_t *image                                   = NULL;
	int entry_index                                  = 0;
	int function_index                               = 0;
	int mutation                                     = 0;
	int number_of_entries                            = 0;
	int result                                       = 0;
	int test_number                                  = 0;
	uint8_t saved_value                              = 0;

	image = (uint8_t *) memory_allocate(
	                     8 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_file_system_btree_build_deep_image(
	          image );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          8 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size     = 4096;
	io_handle->container_size = 8 * 4096;

	result = fsapfs_test_file_system_btree_initialize_data_block_vector(
	          &data_block_vector,
	          io_handle,
	          8 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_object_map_btree_initialize(
	          &object_map_btree,
	          io_handle,
	          data_block_vector,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          io_handle,
	          NULL,
	          data_block_vector,
	          object_map_btree,
	          1,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < FSAPFS_TEST_FILE_SYSTEM_BTREE_NUMBER_OF_NODE_FUNCTIONS;
	     function_index++ )
	{
		result = libfsapfs_btree_node_initialize(
		          &node,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsapfs_btree_node_read_data(
		          node,
		          &( image[ node_block_numbers[ function_index ] * 4096 ] ),
		          4096,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsapfs_btree_node_get_number_of_entries(
		          node,
		          &number_of_entries,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_LESS_THAN_INT(
		 "number_of_entries",
		 number_of_entries,
		 9 );

		for( entry_index = 0;
		     entry_index < number_of_entries;
		     entry_index++ )
		{
			result = libfsapfs_btree_node_get_entry_by_index(
			          node,
			          entry_index,
			          &( entries[ entry_index ] ),
			          &error );

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			saved_entries[ entry_index ] = *( entries[ entry_index ] );
		}
		result = fsapfs_test_file_system_btree_run_node_function(
		          function_index,
		          file_system_btree,
		          file_io_handle,
		          node,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		node_header   = node->node_header;
		entries_array = node->entries_array;

		/* Mutations: 0: missing node header, 1: other node type, 2: missing entries array,
		 * 3: missing entry, 4: missing key data, 5: key data too small, 6: key data of the common
		 * header only, 7: value data of the wrong size
		 */
		for( mutation = 0;
		     mutation < 8;
		     mutation++ )
		{
			if( mutation == 0 )
			{
				node->node_header = NULL;
			}
			else if( mutation == 1 )
			{
				node_header->flags ^= 0x0002;
			}
			else if( mutation == 2 )
			{
				node->entries_array = NULL;
			}
			for( entry_index = 0;
			     entry_index < number_of_entries;
			     entry_index++ )
			{
				if( mutation == 3 )
				{
					result = libcdata_array_set_entry_by_index(
					          entries_array,
					          entry_index,
					          NULL,
					          &error );

					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				else if( mutation == 4 )
				{
					entries[ entry_index ]->key_data = NULL;
				}
				else if( mutation == 5 )
				{
					entries[ entry_index ]->key_data_size = 4;
				}
				else if( mutation == 6 )
				{
					entries[ entry_index ]->key_data_size = 8;
				}
				else if( mutation == 7 )
				{
					entries[ entry_index ]->value_data_size = 1;
				}
			}
			result = fsapfs_test_file_system_btree_run_node_function(
			          function_index,
			          file_system_btree,
			          file_io_handle,
			          node,
			          &error );

			/* Restore the node
			 */
			node->node_header   = node_header;
			node->entries_array = entries_array;

			if( mutation == 1 )
			{
				node_header->flags ^= 0x0002;
			}
			for( entry_index = 0;
			     entry_index < number_of_entries;
			     entry_index++ )
			{
				*( entries[ entry_index ] ) = saved_entries[ entry_index ];

				if( mutation == 3 )
				{
					libcdata_array_set_entry_by_index(
					 entries_array,
					 entry_index,
					 (intptr_t *) entries[ entry_index ],
					 NULL );
				}
			}
			/* Branch nodes are searched with only the common header of the key and the lookup of
			 * an entry by identifier works on both node types and only needs the key
			 */
			if( ( ( mutation == 6 )
			  &&  ( function_index >= 5 ) )
			 || ( ( function_index == 10 )
			  &&  ( ( mutation == 1 )
			   ||   ( mutation == 7 ) ) ) )
			{
				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			else
			{
				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				FSAPFS_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		result = libfsapfs_btree_node_free(
		          &node,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test get_root_node and get_sub_node with unsupported values
	 */
	for( test_number = 0;
	     test_number < 9;
	     test_number++ )
	{
		saved_value = image[ damaged_offsets[ test_number ] ];

		image[ damaged_offsets[ test_number ] ] = damaged_values[ test_number ];

		result = libfsapfs_file_system_btree_free(
		          &file_system_btree,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          io_handle,
		          NULL,
		          data_block_vector,
		          object_map_btree,
		          1,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number < 6 )
		{
			result = libfsapfs_file_system_btree_get_root_node(
			          file_system_btree,
			          file_io_handle,
			          1,
			          &root_node,
			          &error );
		}
		else
		{
			result = libfsapfs_file_system_btree_get_sub_node(
			          file_system_btree,
			          file_io_handle,
			          4,
			          &root_node,
			          &error );
		}
		image[ damaged_offsets[ test_number ] ] = saved_value;

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "root_node",
		 root_node );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test block numbers out of bounds and a missing IO handle
	 */
	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          (uint64_t) INT_MAX + 1,
	          &root_node,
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

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          (uint64_t) INT_MAX + 1,
	          &root_node,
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

	file_system_btree->io_handle = NULL;

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          1,
	          &root_node,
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

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          4,
	          &root_node,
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

	file_system_btree->io_handle = io_handle;

	/* Clean up
	 */
	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_object_map_btree_free(
	          &object_map_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_free(
	          &data_block_vector,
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
	if( node != NULL )
	{
		libfsapfs_btree_node_free(
		 &node,
		 NULL );
	}
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );
	}
	if( object_map_btree != NULL )
	{
		libfsapfs_object_map_btree_free(
		 &object_map_btree,
		 NULL );
	}
	if( data_block_vector != NULL )
	{
		libfdata_vector_free(
		 &data_block_vector,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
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

/* Tests the lookups by name and path with invalid arguments
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_lookup_arguments(
     void )
{
	/* A name that is not valid UTF-8 and UTF-16
	 */
	uint8_t utf8_string[ 2 ]   = { '/', 0xff };
	uint16_t utf16_string[ 2 ] = { '/', 0xdc00 };

	libcerror_error_t *error                         = NULL;
	libfsapfs_directory_record_t *directory_record   = NULL;
	libfsapfs_file_system_btree_t *file_system_btree = NULL;
	libfsapfs_inode_t *inode                         = NULL;
	size_t string_length                             = 0;
	int function_index                               = 0;
	int result                                       = 0;
	int test_number                                  = 0;

	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test cases: 0: string length too large, 1: inode already set, 2: directory record
	 * already set
	 */
	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 3;
		     test_number++ )
		{
			string_length    = ( test_number == 0 ) ? (size_t) SSIZE_MAX + 1 : 2;
			inode            = ( test_number == 1 ) ? (libfsapfs_inode_t *) 0x12345678UL : NULL;
			directory_record = ( test_number == 2 ) ? (libfsapfs_directory_record_t *) 0x12345678UL : NULL;

			switch( function_index )
			{
				case 0:
					result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
					          file_system_btree, NULL, 2, utf8_string, string_length, 1, &inode, &directory_record, &error );
					break;

				case 1:
					result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
					          file_system_btree, NULL, 2, utf8_string, string_length, 1, &inode, &directory_record, &error );
					break;

				case 2:
					result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
					          file_system_btree, NULL, 2, utf16_string, string_length, 1, &inode, &directory_record, &error );
					break;

				case 3:
					result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
					          file_system_btree, NULL, 2, utf16_string, string_length, 1, &inode, &directory_record, &error );
					break;
			}
			inode            = NULL;
			directory_record = NULL;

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
	}
	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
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
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );
	}
	return( 0 );
}

/* Tests lookups with cached nodes or caches that are damaged and with a tree that refers to itself
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_cached_nodes(
     void )
{
	libfsapfs_btree_entry_t saved_entries[ 8 ];
	libfsapfs_btree_entry_t *entries[ 8 ];

	/* The results and values of the lookups without damage
	 */
	uint64_t expected_value[ 11 ] = {
		4, 3, 3, 2, 16, 22, 16, 18, 18, 18, 18 };

	/* A name that is not valid UTF-8 and UTF-16
	 */
	uint8_t utf8_string[ 2 ]   = { '/', 0xff };
	uint16_t utf16_string[ 2 ] = { '/', 0xdc00 };

	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libfcache_cache_t *saved_cache                   = NULL;
	libfdata_vector_t *data_block_vector             = NULL;
	libfsapfs_btree_node_header_t *node_header       = NULL;
	libfsapfs_btree_node_t *node                     = NULL;
	libfsapfs_directory_record_t *directory_record   = NULL;
	libfsapfs_file_system_btree_t *file_system_btree = NULL;
	libfsapfs_inode_t *inode                         = NULL;
	libfsapfs_io_handle_t *io_handle                 = NULL;
	libfsapfs_object_map_btree_t *object_map_btree   = NULL;
	uint8_t *image                                   = NULL;
	uint64_t value                                   = 0;
	int block_number                                 = 0;
	int consumed                                     = 0;
	int entry_index                                  = 0;
	int number_of_entries                            = 0;
	int operation                                    = 0;
	int result                                       = 0;
	int test_number                                  = 0;

	image = (uint8_t *) memory_allocate(
	                     8 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_file_system_btree_build_deep_image(
	          image );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          8 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size     = 4096;
	io_handle->container_size = 8 * 4096;

	result = fsapfs_test_file_system_btree_initialize_data_block_vector(
	          &data_block_vector,
	          io_handle,
	          8 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_object_map_btree_initialize(
	          &object_map_btree,
	          io_handle,
	          data_block_vector,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test cases: 0 and 1: missing node cache for the root node and a sub node,
	 * 2 - 7: a cached node without node header, block 1 is the root node, 8: cached branch
	 * node of which the entries have keys that are too small for a file extent
	 */
	for( test_number = 0;
	     test_number < 9;
	     test_number++ )
	{
		for( operation = 0;
		     operation < 11;
		     operation++ )
		{
			result = libfsapfs_file_system_btree_initialize(
			          &file_system_btree,
          io_handle,
          NULL,
          data_block_vector,
          object_map_btree,
          1,
          0,
			          &error );

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			block_number = ( test_number == 8 ) ? 3 : test_number - 1;

			if( test_number >= 2 )
			{
				if( block_number == 1 )
				{
					result = libfsapfs_file_system_btree_get_root_node(
					          file_system_btree,
					          file_io_handle,
					          1,
					          &node,
					          &error );
				}
				else
				{
					result = libfsapfs_file_system_btree_get_sub_node(
					          file_system_btree,
					          file_io_handle,
					          (uint64_t) block_number,
					          &node,
					          &error );
				}
				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			saved_cache = file_system_btree->node_cache;
			node_header = NULL;

			if( test_number < 2 )
			{
				file_system_btree->node_cache = NULL;
			}
			else if( test_number < 8 )
			{
				node_header       = node->node_header;
				node->node_header = NULL;
			}
			else
			{
				result = libfsapfs_btree_node_get_number_of_entries(
				          node,
				          &number_of_entries,
				          &error );

				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				for( entry_index = 0;
				     entry_index < number_of_entries;
				     entry_index++ )
				{
					result = libfsapfs_btree_node_get_entry_by_index(
					          node,
					          entry_index,
					          &( entries[ entry_index ] ),
					          &error );

					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					saved_entries[ entry_index ]         = *( entries[ entry_index ] );
					entries[ entry_index ]->key_data_size = 8;
				}
			}
			if( test_number == 1 )
			{
				node   = NULL;
				result = libfsapfs_file_system_btree_get_sub_node(
				          file_system_btree,
				          file_io_handle,
				          4,
				          &node,
				          &error );
			}
			else
			{
				result = fsapfs_test_file_system_btree_run_lookup(
				          operation,
				          file_system_btree,
				          file_io_handle,
				          &value,
				          &error );
			}
			file_system_btree->node_cache = saved_cache;

			if( node_header != NULL )
			{
				node->node_header = node_header;
			}
			if( test_number == 8 )
			{
				for( entry_index = 0;
				     entry_index < number_of_entries;
				     entry_index++ )
				{
					*( entries[ entry_index ] ) = saved_entries[ entry_index ];
				}
			}
			/* A lookup that does not use the node succeeds, every lookup uses the node cache
			 * and the root node
			 */
			if( ( test_number < 3 )
			 || ( result == -1 ) )
			{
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
			else
			{
				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				FSAPFS_TEST_ASSERT_EQUAL_UINT64(
				 "value",
				 value,
				 expected_value[ operation ] );
			}

			result = libfsapfs_file_system_btree_free(
			          &file_system_btree,
			          &error );

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	/* Test names that are not valid
	 */
	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          io_handle,
	          NULL,
	          data_block_vector,
	          object_map_btree,
	          1,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          &( utf8_string[ 1 ] ),
	          1,
	          1,
	          &inode,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf8_string,
	          2,
	          1,
	          &inode,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          &( utf16_string[ 1 ] ),
	          1,
	          1,
	          &inode,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_string,
	          2,
	          1,
	          &inode,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          5,
	          &node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
	          file_system_btree,
	          node,
	          2,
	          &( utf8_string[ 1 ] ),
	          1,
	          0,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          5,
	          &node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
	          file_system_btree,
	          node,
	          2,
	          &( utf16_string[ 1 ] ),
	          1,
	          0,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          1,
	          &node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          node,
	          2,
	          &( utf8_string[ 1 ] ),
	          1,
	          0,
	          1,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          1,
	          &node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          node,
	          2,
	          &( utf16_string[ 1 ] ),
	          1,
	          0,
	          1,
	          &directory_record,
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

	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A branch node that refers to itself is rejected by the recursion depth limit
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image[ ( 2 * 4096 ) + 4096 - 8 ] ),
	 (uint64_t) 0x602 );

	result = libfsapfs_object_map_btree_free(
	          &object_map_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_free(
	          &data_block_vector,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_file_system_btree_initialize_data_block_vector(
	          &data_block_vector,
	          io_handle,
	          8 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( operation = 0;
	     operation < 11;
	     operation++ )
	{
		result = fsapfs_test_file_system_btree_run_operation(
		          operation,
		          io_handle,
		          file_io_handle,
		          data_block_vector,
		          NULL,
		          0,
		          &consumed,
		          &value,
		          &error );

		/* The root node and the other branch node are not affected
		 */
		if( result == -1 )
		{
			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else if( ( operation == 0 )
		      || ( operation == 3 ) )
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );
		}
	}
	result = libfdata_vector_free(
	          &data_block_vector,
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
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );
	}
	if( object_map_btree != NULL )
	{
		libfsapfs_object_map_btree_free(
		 &object_map_btree,
		 NULL );
	}
	if( data_block_vector != NULL )
	{
		libfdata_vector_free(
		 &data_block_vector,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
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

/* Tests the functions that read B-tree nodes with missing arguments
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_missing_arguments(
     void )
{
	uint8_t value_data[ 8 ]                          = { 0 };
	libfsapfs_btree_entry_t entry_without_value      = { NULL, 0, NULL, 0 };
	libfsapfs_btree_entry_t entry_with_value         = { NULL, 0, NULL, 8 };
	uint64_t block_number                            = 0;
	libcerror_error_t *error                         = NULL;
	libfsapfs_file_system_btree_t *file_system_btree = NULL;
	int result                                       = 0;

	entry_with_value.value_data = value_data;

	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
	          NULL,
	          &entry_without_value,
	          1,
	          &block_number,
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

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
	          NULL,
	          &entry_with_value,
	          1,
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

	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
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
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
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

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_initialize",
	 fsapfs_test_file_system_btree_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_free",
	 fsapfs_test_file_system_btree_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_branch_and_leaf",
	 fsapfs_test_file_system_btree_branch_and_leaf );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_deep_tree",
	 fsapfs_test_file_system_btree_deep_tree );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_damaged_nodes",
	 fsapfs_test_file_system_btree_damaged_nodes );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_lookup_arguments",
	 fsapfs_test_file_system_btree_lookup_arguments );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_cached_nodes",
	 fsapfs_test_file_system_btree_cached_nodes );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_missing_arguments",
	 fsapfs_test_file_system_btree_missing_arguments );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
