/*
 * Library compressed_data_handle type test program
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

#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfdata.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_compressed_data_handle.h"
#include "../libfsapfs/libfsapfs_data_stream.h"
#include "../libfsapfs/libfsapfs_definitions.h"

/* Single chunk (7) LZVN compressed data
 */
uint8_t fsapfs_test_compressed_data_handle_lzvn_chunk_compressed_data1[ 35 ] = {
	0x66, 0x70, 0x6d, 0x63, 0x07, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xe0, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d,
	0x0e, 0x0f, 0x06 };

/* Single chunk raw (9) compressed data
 */
uint8_t fsapfs_test_compressed_data_handle_raw_chunk_compressed_data1[ 33 ] = {
	0x66, 0x70, 0x6d, 0x63, 0x09, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xcc, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f };

/* Multi chunk raw (10) compressed data
 */
uint8_t fsapfs_test_compressed_data_handle_raw_compressed_data1[ 25 ] = {
	0x08, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0xcc, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
	0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

/* Single chunk unknown5 (5) compressed data
 */
uint8_t fsapfs_test_compressed_data_handle_unknown5_compressed_data1[ 32 ] = {
	0x66, 0x70, 0x6d, 0x63, 0x05, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

/* Multi block DEFLATE (4) resource fork compressed data (2 blocks, 319 bytes)
 */
uint8_t fsapfs_test_compressed_data_handle_deflate_compressed_data1[ 319 ] = {
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x3f, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x00,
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
	/* Offset 256: compressed data size, number of blocks = 2, block 0 off=20 sz=27, block 1 off=47 sz=12
	 */
	0x3f, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00,
	0x2f, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
	/* Offset 280 (260+20): block 0 zlib stored stream (16 bytes 0x00..0x0f, adler32=0x02b80079)
	 */
	0x78, 0x01, 0x01, 0x10, 0x00, 0xef, 0xff, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
	0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x02, 0xb8, 0x00, 0x79,
	/* Offset 307 (260+47): block 1 raw 0xff + 11 bytes
	 */
	0xff, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a };

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_compressed_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_compressed_data_handle_initialize(
     void )
{
	libcerror_error_t *error                                   = NULL;
	libfdata_stream_t *compressed_data_stream                  = NULL;
	libfsapfs_compressed_data_handle_t *compressed_data_handle = NULL;
	int result                                                 = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                            = 3;
	int number_of_memset_fail_tests                            = 1;
	int test_number                                            = 0;
#endif

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_lzvn_chunk_compressed_data1,
	          35,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_lzvn_chunk_compressed_data1,
	          35,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_compressed_data_handle_initialize(
	          NULL,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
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

	compressed_data_handle = (libfsapfs_compressed_data_handle_t *) 0x12345678UL;

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
	          &error );

	compressed_data_handle = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          NULL,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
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

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          -1,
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

#if defined( HAVE_FSAPFS_TEST_MEMORY )

#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_compressed_data_handle_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_compressed_data_handle_initialize(
		          &compressed_data_handle,
		          compressed_data_stream,
		          16,
		          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( compressed_data_handle != NULL )
			{
				libfsapfs_compressed_data_handle_free(
				 &compressed_data_handle,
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
			 "compressed_data_handle",
			 compressed_data_handle );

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
		/* Test libfsapfs_compressed_data_handle_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_compressed_data_handle_initialize(
		          &compressed_data_handle,
		          compressed_data_stream,
		          16,
		          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( compressed_data_handle != NULL )
			{
				libfsapfs_compressed_data_handle_free(
				 &compressed_data_handle,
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
			 "compressed_data_handle",
			 compressed_data_handle );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &compressed_data_stream,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compressed_data_handle != NULL )
	{
		libfsapfs_compressed_data_handle_free(
		 &compressed_data_handle,
		 NULL );
	}
	if( compressed_data_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_data_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_compressed_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_compressed_data_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_compressed_data_handle_free(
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

/* Tests the libfsapfs_compressed_data_handle_get_compressed_block_offsets function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_compressed_data_handle_get_compressed_block_offsets(
     void )
{
	libcerror_error_t *error                                   = NULL;
	libfdata_stream_t *compressed_data_stream                  = NULL;
	libfsapfs_compressed_data_handle_t *compressed_data_handle = NULL;
	int result                                                 = 0;

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_lzvn_chunk_compressed_data1,
	          35,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test regular cases
	 */
	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_raw_chunk_compressed_data1,
	          33,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test regular cases
	 */
	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_raw_compressed_data1,
	          25,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test regular cases
	 */
	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_lzvn_chunk_compressed_data1,
	          35,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test error cases
	 */
	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          NULL,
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

	/* Test calling get_compressed_block_offsets twice (already set)
	 */
	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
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

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test multi-block DEFLATE resource fork
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_deflate_compressed_data1,
	          319,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_DEFLATE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_stream = NULL;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test malloc failing on compressed_block_offsets allocation
	 */
	fsapfs_test_malloc_attempts_before_fail = 0;

	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	if( fsapfs_test_malloc_attempts_before_fail != -1 )
	{
		fsapfs_test_malloc_attempts_before_fail = -1;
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

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UNKNOWN5 compression method
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_unknown5_compressed_data1,
	          32,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_UNKNOWN5,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_stream = NULL;

	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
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
	if( compressed_data_handle != NULL )
	{
		libfsapfs_compressed_data_handle_free(
		 &compressed_data_handle,
		 NULL );
	}
	if( compressed_data_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_data_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_compressed_data_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_compressed_data_handle_read_segment_data(
     void )
{
	uint8_t expected_segment_data[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	uint8_t segment_data[ 32 ];

	libcerror_error_t *error                                   = NULL;
	libfdata_stream_t *compressed_data_stream                  = NULL;
	libfsapfs_compressed_data_handle_t *compressed_data_handle = NULL;
	ssize_t read_count                                         = 0;
	int result                                                 = 0;

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_lzvn_chunk_compressed_data1,
	          35,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test regular cases
	 */
	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              16,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          expected_segment_data,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_raw_chunk_compressed_data1,
	          33,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test regular cases
	 */
	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              16,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          expected_segment_data,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_raw_compressed_data1,
	          25,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test regular cases
	 */
	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              16,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          expected_segment_data,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases on invalid/corrupt streams for get_compressed_block_offsets
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_deflate_compressed_data1,
	          319,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_DEFLATE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_stream = NULL;

	/* Test reading DEFLATE partial read (8 bytes) + remaining 8 bytes + EOF (0 bytes)
	 */
	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              8,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              &( segment_data[ 8 ] ),
	              8,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          expected_segment_data,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              8,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with valid compressed_data_handle
	 */
	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              segment_data,
	              32,
	              0,
	              0,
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

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              -1,
	              0,
	              segment_data,
	              32,
	              0,
	              0,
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

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              NULL,
	              32,
	              0,
	              0,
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

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              0,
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

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test UNKNOWN5 read_segment_data (partial + clamped to remaining size)
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_unknown5_compressed_data1,
	          32,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_UNKNOWN5,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_stream = NULL;

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              8,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              32,
	              0,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test uncompressed_data_size > block_size mismatch error
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_raw_chunk_compressed_data1,
	          33,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          70000,
	          LIBFSAPFS_COMPRESSION_METHOD_RAW,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_stream = NULL;

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              segment_data,
	              16,
	              0,
	              0,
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

	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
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
	if( compressed_data_handle != NULL )
	{
		libfsapfs_compressed_data_handle_free(
		 &compressed_data_handle,
		 NULL );
	}
	if( compressed_data_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_data_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_compressed_data_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_compressed_data_handle_seek_segment_offset(
     void )
{
	libcerror_error_t *error                                   = NULL;
	libfdata_stream_t *compressed_data_stream                  = NULL;
	libfsapfs_compressed_data_handle_t *compressed_data_handle = NULL;
	off64_t offset                                             = 0;
	int result                                                 = 0;

	/* Initialize test
	 */
	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_lzvn_chunk_compressed_data1,
	          35,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_stream",
	 compressed_data_stream );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          16,
	          LIBFSAPFS_COMPRESSION_METHOD_LZVN,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_data_stream = NULL;

	/* Test regular cases
	 */
	offset = libfsapfs_compressed_data_handle_seek_segment_offset(
	          compressed_data_handle,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libfsapfs_compressed_data_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfsapfs_compressed_data_handle_seek_segment_offset(
	          compressed_data_handle,
	          NULL,
	          -1,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfsapfs_compressed_data_handle_seek_segment_offset(
	          compressed_data_handle,
	          NULL,
	          0,
	          0,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "compressed_data_handle",
	 compressed_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compressed_data_handle != NULL )
	{
		libfsapfs_compressed_data_handle_free(
		 &compressed_data_handle,
		 NULL );
	}
	if( compressed_data_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_data_stream,
		 NULL );
	}
	return( 0 );
}

/* Reads uncompressed data from compressed data with a new compressed data handle
 * Returns the result of the read segment data function
 */
static ssize_t fsapfs_test_compressed_data_handle_read_compressed_data(
                const uint8_t *compressed_data,
                size_t compressed_data_size,
                int compression_method,
                size64_t uncompressed_data_size,
                off64_t offset,
                uint8_t *data,
                size_t data_size,
                libcerror_error_t **error )
{
	libfdata_stream_t *compressed_data_stream                  = NULL;
	libfsapfs_compressed_data_handle_t *compressed_data_handle = NULL;
	ssize_t read_count                                         = -1;

	if( libfsapfs_data_stream_initialize_from_data(
	     &compressed_data_stream,
	     compressed_data,
	     compressed_data_size,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libfsapfs_compressed_data_handle_initialize(
	     &compressed_data_handle,
	     compressed_data_stream,
	     uncompressed_data_size,
	     compression_method,
	     error ) != 1 )
	{
		libfdata_stream_free(
		 &compressed_data_stream,
		 NULL );

		return( -1 );
	}
	if( libfsapfs_compressed_data_handle_seek_segment_offset(
	     compressed_data_handle,
	     NULL,
	     0,
	     0,
	     offset,
	     error ) == offset )
	{
		read_count = libfsapfs_compressed_data_handle_read_segment_data(
		              compressed_data_handle,
		              NULL,
		              0,
		              0,
		              data,
		              data_size,
		              0,
		              0,
		              error );
	}
	/* The compressed data stream is freed by the compressed data handle
	 */
	libfsapfs_compressed_data_handle_free(
	 &compressed_data_handle,
	 NULL );

	return( read_count );
}

/* Writes the headers of DEFLATE compressed data with 2 blocks that are stored uncompressed (0xff)
 * The first block contains 65536 bytes of 'A' and the second block "BBBBB"
 * Returns the size of the compressed data
 */
static size_t fsapfs_test_compressed_data_handle_build_deflate_data(
               uint8_t *data )
{
	memory_set(
	 data,
	 0,
	 70000 );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 0 ] ),
	 (uint32_t) 0x100 );

	/* The footer offset and size
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 4 ] ),
	 (uint32_t) 280 + 65537 + 6 );
	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 12 ] ),
	 (uint32_t) 4 );

	/* The number of blocks and the block offsets, relative to offset 0x104
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 260 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 264 ] ),
	 (uint32_t) 280 - 0x104 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 272 ] ),
	 (uint32_t) 280 + 65537 - 0x104 );

	data[ 280 ] = 0xff;

	memory_set(
	 &( data[ 281 ] ),
	 'A',
	 65536 );

	data[ 280 + 65537 ] = 0xff;

	memory_set(
	 &( data[ 280 + 65538 ] ),
	 'B',
	 5 );

	return( 280 + 65537 + 6 + 4 );
}

/* Writes RAW compressed data with 2 blocks
 * The first block contains 65536 bytes of 'A' and the second block "BBBBB"
 * Returns the size of the compressed data
 */
static size_t fsapfs_test_compressed_data_handle_build_raw_data(
               uint8_t *data )
{
	memory_set(
	 data,
	 0,
	 70000 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 (uint32_t) 8 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 (uint32_t) 8 + 65537 );

	data[ 8 ] = 0xcc;

	memory_set(
	 &( data[ 9 ] ),
	 'A',
	 65536 );

	data[ 8 + 65537 ] = 0xcc;

	memory_set(
	 &( data[ 8 + 65538 ] ),
	 'B',
	 5 );

	return( 8 + 65537 + 6 );
}

/* Tests reading multiple blocks and invalid compressed data
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_compressed_data_handle_blocks(
     void )
{
	/* Changes to the DEFLATE (0 - 6) and RAW (7 - 11) data that are not supported:
	 * descriptors offset, number of blocks of 0, too large and
	 * exceeding the block descriptors, block offset too small and block offsets that go backwards
	 */
	uint32_t damaged_offsets[ 12 ] = {
		0, 260, 260, 260, 260, 264, 272,
		0, 0, 4, 0, 4 };
	uint32_t damaged_values[ 12 ] = {
		0x200, 0, 0x20000001, 0x01000000, 10000, 4, 0,
		4, 0x10001, 4, 0x10000, 0x100000 };

	uint8_t data[ 16 ];

	libcerror_error_t *error    = NULL;
	uint8_t *compressed_data    = NULL;
	size_t compressed_data_size = 0;
	ssize_t read_count          = 0;
	int compression_method      = 0;
	int result                  = 0;
	int test_number             = 0;

	compressed_data = (uint8_t *) memory_allocate(
	                               70000 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data",
	 compressed_data );

	/* Test regular cases: a read that spans both blocks
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		if( test_number == 0 )
		{
			compressed_data_size = fsapfs_test_compressed_data_handle_build_deflate_data(
			                        compressed_data );
			compression_method   = LIBFSAPFS_COMPRESSION_METHOD_DEFLATE;
		}
		else
		{
			compressed_data_size = fsapfs_test_compressed_data_handle_build_raw_data(
			                        compressed_data );
			compression_method   = LIBFSAPFS_COMPRESSION_METHOD_RAW;
		}
		read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
		              compressed_data,
		              compressed_data_size,
		              compression_method,
		              65541,
		              65534,
		              data,
		              7,
		              &error );

		FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 7 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = memory_compare(
		          data,
		          "AABBBBB",
		          7 );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* Nothing is read at the end of the data
		 */
		read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
		              compressed_data,
		              compressed_data_size,
		              compression_method,
		              65541,
		              65541,
		              data,
		              7,
		              &error );

		FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		/* Test error cases: an offset beyond the number of blocks and a block that is smaller
		 * than the uncompressed data size
		 */
		read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
		              compressed_data,
		              compressed_data_size,
		              compression_method,
		              200000,
		              140000,
		              data,
		              7,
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

		read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
		              compressed_data,
		              compressed_data_size,
		              compression_method,
		              66000,
		              65900,
		              data,
		              7,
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

		/* Data that is cut off
		 */
		read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
		              compressed_data,
		              ( test_number == 0 ) ? 100 : 6,
		              compression_method,
		              65541,
		              0,
		              data,
		              7,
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
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		if( test_number < 7 )
		{
			compressed_data_size = fsapfs_test_compressed_data_handle_build_deflate_data(
			                        compressed_data );
			compression_method   = LIBFSAPFS_COMPRESSION_METHOD_DEFLATE;
		}
		else
		{
			compressed_data_size = fsapfs_test_compressed_data_handle_build_raw_data(
			                        compressed_data );
			compression_method   = LIBFSAPFS_COMPRESSION_METHOD_RAW;
		}
		/* The DEFLATE header values are stored big-endian
		 */
		if( ( test_number < 7 )
		 && ( damaged_offsets[ test_number ] < 16 ) )
		{
			byte_stream_copy_from_uint32_big_endian(
			 &( compressed_data[ damaged_offsets[ test_number ] ] ),
			 damaged_values[ test_number ] );
		}
		else
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( compressed_data[ damaged_offsets[ test_number ] ] ),
			 damaged_values[ test_number ] );
		}
		read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
		              compressed_data,
		              compressed_data_size,
		              compression_method,
		              65541,
		              0,
		              data,
		              7,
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
	/* A single block of compression method 5 reads as 0-byte values
	 */
	memory_set(
	 data,
	 0xaa,
	 16 );

	read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
	              fsapfs_test_compressed_data_handle_raw_chunk_compressed_data1,
	              33,
	              LIBFSAPFS_COMPRESSION_METHOD_UNKNOWN5,
	              4,
	              0,
	              data,
	              16,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT8(
	 "data[ 3 ]",
	 data[ 3 ],
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT8(
	 "data[ 4 ]",
	 data[ 4 ],
	 0xaa );

	/* The header of a single block that is cut off and a single block that is too large
	 */
	read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
	              fsapfs_test_compressed_data_handle_raw_chunk_compressed_data1,
	              8,
	              LIBFSAPFS_COMPRESSION_METHOD_UNKNOWN5,
	              4,
	              0,
	              data,
	              16,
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

	memory_set(
	 compressed_data,
	 0,
	 70000 );

	memory_copy(
	 compressed_data,
	 "fpmc",
	 4 );

	read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
	              compressed_data,
	              65539,
	              LIBFSAPFS_COMPRESSION_METHOD_RAW,
	              4,
	              0,
	              data,
	              16,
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

	/* A block offset table that is too small to contain the end of a block
	 */
	memory_set(
	 compressed_data,
	 0,
	 16 );

	compressed_data[ 0 ] = 4;
	compressed_data[ 4 ] = 0xcc;

	read_count = fsapfs_test_compressed_data_handle_read_compressed_data(
	              compressed_data,
	              8,
	              LIBFSAPFS_COMPRESSION_METHOD_RAW,
	              3,
	              0,
	              data,
	              3,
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

	memory_free(
	 compressed_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compressed_data != NULL )
	{
		memory_free(
		 compressed_data );
	}
	return( 0 );
}

/* Tests the compressed data handle with a missing compressed data stream and a failing memset
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_compressed_data_handle_missing_values(
     void )
{
#if defined( HAVE_FSAPFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	uint8_t data[ 16 ];
	ssize_t read_count                                         = 0;
#endif
	libcerror_error_t *error                                   = NULL;
	libfdata_stream_t *compressed_data_stream                  = NULL;
	libfdata_stream_t *saved_stream                            = NULL;
	libfsapfs_compressed_data_handle_t *compressed_data_handle = NULL;
	int result                                                 = 0;

	result = libfsapfs_data_stream_initialize_from_data(
	          &compressed_data_stream,
	          fsapfs_test_compressed_data_handle_raw_chunk_compressed_data1,
	          33,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_compressed_data_handle_initialize(
	          &compressed_data_handle,
	          compressed_data_stream,
	          4,
	          LIBFSAPFS_COMPRESSION_METHOD_UNKNOWN5,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_stream = NULL;

	saved_stream = compressed_data_handle->compressed_data_stream;

	compressed_data_handle->compressed_data_stream = NULL;

	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	compressed_data_handle->compressed_data_stream = saved_stream;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#if defined( HAVE_FSAPFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	result = libfsapfs_compressed_data_handle_get_compressed_block_offsets(
	          compressed_data_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsapfs_test_memset_attempts_before_fail = 0;

	read_count = libfsapfs_compressed_data_handle_read_segment_data(
	              compressed_data_handle,
	              NULL,
	              0,
	              0,
	              data,
	              16,
	              0,
	              0,
	              &error );

	if( fsapfs_test_memset_attempts_before_fail != -1 )
	{
		fsapfs_test_memset_attempts_before_fail = -1;
	}
	else
	{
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
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */
	result = libfsapfs_compressed_data_handle_free(
	          &compressed_data_handle,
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
	if( compressed_data_handle != NULL )
	{
		libfsapfs_compressed_data_handle_free(
		 &compressed_data_handle,
		 NULL );
	}
	if( compressed_data_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_data_stream,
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
	 "libfsapfs_compressed_data_handle_initialize",
	 fsapfs_test_compressed_data_handle_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_compressed_data_handle_free",
	 fsapfs_test_compressed_data_handle_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_compressed_data_handle_get_compressed_block_offsets",
	 fsapfs_test_compressed_data_handle_get_compressed_block_offsets );

	FSAPFS_TEST_RUN(
	 "libfsapfs_compressed_data_handle_read_segment_data",
	 fsapfs_test_compressed_data_handle_read_segment_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_compressed_data_handle_seek_segment_offset",
	 fsapfs_test_compressed_data_handle_seek_segment_offset );

	FSAPFS_TEST_RUN(
	 "libfsapfs_compressed_data_handle_blocks",
	 fsapfs_test_compressed_data_handle_blocks );

	FSAPFS_TEST_RUN(
	 "libfsapfs_compressed_data_handle_missing_values",
	 fsapfs_test_compressed_data_handle_missing_values );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

