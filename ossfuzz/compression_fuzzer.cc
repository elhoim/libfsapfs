/*
 * OSS-Fuzz target for libfsapfs compression functions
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libfsapfs.h"

#include "../libfsapfs/libfsapfs_compressed_data_header.h"
#include "../libfsapfs/libfsapfs_compression.h"
#include "../libfsapfs/libfsapfs_definitions.h"
#include "../libfsapfs/libfsapfs_deflate.h"

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t uncompressed_data[ 64 * 1024 ];

	libfsapfs_compressed_data_header_t *compressed_data_header = NULL;
	size_t uncompressed_data_size                              = 0;

	if( libfsapfs_compressed_data_header_initialize(
	     &compressed_data_header,
	     NULL ) == 1 )
	{
		libfsapfs_compressed_data_header_read_data(
		 compressed_data_header,
		 data,
		 size,
		 NULL );

		libfsapfs_compressed_data_header_free(
		 &compressed_data_header,
		 NULL );
	}
	uncompressed_data_size = sizeof( uncompressed_data );

	libfsapfs_deflate_decompress_zlib(
	 data,
	 size,
	 uncompressed_data,
	 &uncompressed_data_size,
	 NULL );

	uncompressed_data_size = sizeof( uncompressed_data );

	libfsapfs_deflate_decompress(
	 data,
	 size,
	 uncompressed_data,
	 &uncompressed_data_size,
	 NULL );

	uncompressed_data_size = sizeof( uncompressed_data );

	libfsapfs_decompress_data(
	 data,
	 size,
	 LIBFSAPFS_COMPRESSION_METHOD_DEFLATE,
	 uncompressed_data,
	 &uncompressed_data_size,
	 NULL );

	uncompressed_data_size = sizeof( uncompressed_data );

	libfsapfs_decompress_data(
	 data,
	 size,
	 LIBFSAPFS_COMPRESSION_METHOD_LZFSE,
	 uncompressed_data,
	 &uncompressed_data_size,
	 NULL );

	uncompressed_data_size = sizeof( uncompressed_data );

	libfsapfs_decompress_data(
	 data,
	 size,
	 LIBFSAPFS_COMPRESSION_METHOD_LZVN,
	 uncompressed_data,
	 &uncompressed_data_size,
	 NULL );

	uncompressed_data_size = sizeof( uncompressed_data );

	libfsapfs_decompress_data(
	 data,
	 size,
	 LIBFSAPFS_COMPRESSION_METHOD_RAW,
	 uncompressed_data,
	 &uncompressed_data_size,
	 NULL );

	return( 0 );
}

} /* extern "C" */
