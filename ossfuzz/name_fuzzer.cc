/*
 * OSS-Fuzz target for libfsapfs name functions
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

#include <byte_stream.h>
#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libfsapfs.h"

#include "../libfsapfs/libfsapfs_name.h"
#include "../libfsapfs/libfsapfs_name_hash.h"

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint16_t utf16_string[ 256 ];

	size_t character_index    = 0;
	size_t split_offset       = 0;
	size_t utf16_string_index = 0;
	size_t utf16_string_size  = 0;
	uint32_t name_hash        = 0;

	if( size == 0 )
	{
		return( 0 );
	}
	libfsapfs_name_hash_calculate_from_utf8_string(
	 &name_hash,
	 data,
	 size,
	 0,
	 NULL );

	libfsapfs_name_hash_calculate_from_utf8_string(
	 &name_hash,
	 data,
	 size,
	 1,
	 NULL );

	utf16_string_size = size / 2;

	if( utf16_string_size > ( sizeof( utf16_string ) / sizeof( uint16_t ) ) )
	{
		utf16_string_size = sizeof( utf16_string ) / sizeof( uint16_t );
	}
	for( character_index = 0;
	     character_index < utf16_string_size;
	     character_index++ )
	{
		byte_stream_copy_to_uint16_little_endian(
		 &( data[ character_index * 2 ] ),
		 utf16_string[ character_index ] );
	}
	libfsapfs_name_hash_calculate_from_utf16_string(
	 &name_hash,
	 utf16_string,
	 utf16_string_size,
	 0,
	 NULL );

	libfsapfs_name_hash_calculate_from_utf16_string(
	 &name_hash,
	 utf16_string,
	 utf16_string_size,
	 1,
	 NULL );

	split_offset = size / 2;

	libfsapfs_name_compare_with_utf8_string(
	 data,
	 split_offset,
	 &( data[ split_offset ] ),
	 size - split_offset,
	 0,
	 NULL );

	libfsapfs_name_compare_with_utf8_string(
	 data,
	 split_offset,
	 &( data[ split_offset ] ),
	 size - split_offset,
	 1,
	 NULL );

	libfsapfs_name_compare_with_utf8_string(
	 data,
	 size,
	 data,
	 size,
	 1,
	 NULL );

	utf16_string_index = ( size - split_offset ) / 2;

	if( utf16_string_index > ( sizeof( utf16_string ) / sizeof( uint16_t ) ) )
	{
		utf16_string_index = sizeof( utf16_string ) / sizeof( uint16_t );
	}
	for( character_index = 0;
	     character_index < utf16_string_index;
	     character_index++ )
	{
		byte_stream_copy_to_uint16_little_endian(
		 &( data[ split_offset + ( character_index * 2 ) ] ),
		 utf16_string[ character_index ] );
	}
	libfsapfs_name_compare_with_utf16_string(
	 data,
	 split_offset,
	 utf16_string,
	 utf16_string_index,
	 0,
	 NULL );

	libfsapfs_name_compare_with_utf16_string(
	 data,
	 split_offset,
	 utf16_string,
	 utf16_string_index,
	 1,
	 NULL );

	return( 0 );
}

} /* extern "C" */
