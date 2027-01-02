/*
 * Library support functions test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsapfs_test_functions.h"
#include "fsapfs_test_getopt.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#if !defined( LIBFSAPFS_HAVE_BFIO )

LIBFSAPFS_EXTERN \
int libfsapfs_check_container_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSAPFS_EXTERN \
int libfsapfs_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSAPFS_EXTERN \
int libfsapfs_container_open_file_io_handle(
     libfsapfs_container_t *container,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsapfs_error_t **error );

#endif /* !defined( LIBFSAPFS_HAVE_BFIO ) */

/* Tests the libfsapfs_get_version function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libfsapfs_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBFSAPFS_VERSION_STRING,
	          9 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfsapfs_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libfsapfs_get_access_flags_read();

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBFSAPFS_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfsapfs_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libfsapfs_get_codepage(
	          &codepage,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_get_codepage(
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

/* Tests the libfsapfs_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libfsapfs_set_codepage(
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_set_codepage(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsapfs_check_container_signature function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_container_signature(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = fsapfs_test_get_narrow_source(
		          source,
		          narrow_source,
		          256,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check container signature
		 */
		result = libfsapfs_check_container_signature(
		          narrow_source,
		          &error );

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsapfs_check_container_signature(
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

	result = libfsapfs_check_container_signature(
	          "",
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

	if( source != NULL )
	{
#if defined( HAVE_FSAPFS_TEST_MEMORY )

		/* Test libfsapfs_check_container_signature with malloc failing in libbfio_file_initialize
		 */
		fsapfs_test_malloc_attempts_before_fail = 0;

		result = libfsapfs_check_container_signature(
		          narrow_source,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsapfs_check_volume_signature function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_volume_signature(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = fsapfs_test_get_narrow_source(
		          source,
		          narrow_source,
		          256,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check volume signature
		 */
		result = libfsapfs_check_volume_signature(
		          narrow_source,
		          &error );

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsapfs_check_volume_signature(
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

	result = libfsapfs_check_volume_signature(
	          "",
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

	if( source != NULL )
	{
#if defined( HAVE_FSAPFS_TEST_MEMORY )

		/* Test libfsapfs_check_volume_signature with malloc failing in libbfio_file_initialize
		 */
		fsapfs_test_malloc_attempts_before_fail = 0;

		result = libfsapfs_check_volume_signature(
		          narrow_source,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsapfs_check_container_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_container_signature_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = fsapfs_test_get_wide_source(
		          source,
		          wide_source,
		          256,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check container signature
		 */
		result = libfsapfs_check_container_signature_wide(
		          wide_source,
		          &error );

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsapfs_check_container_signature_wide(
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

	result = libfsapfs_check_container_signature_wide(
	          L"",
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

	if( source != NULL )
	{
#if defined( HAVE_FSAPFS_TEST_MEMORY )

		/* Test libfsapfs_check_container_signature_wide with malloc failing in libbfio_file_initialize
		 */
		fsapfs_test_malloc_attempts_before_fail = 0;

		result = libfsapfs_check_container_signature_wide(
		          wide_source,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsapfs_check_volume_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_volume_signature_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = fsapfs_test_get_wide_source(
		          source,
		          wide_source,
		          256,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check volume signature
		 */
		result = libfsapfs_check_volume_signature_wide(
		          wide_source,
		          &error );

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsapfs_check_volume_signature_wide(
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

	result = libfsapfs_check_volume_signature_wide(
	          L"",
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

	if( source != NULL )
	{
#if defined( HAVE_FSAPFS_TEST_MEMORY )

		/* Test libfsapfs_check_volume_signature_wide with malloc failing in libbfio_file_initialize
		 */
		fsapfs_test_malloc_attempts_before_fail = 0;

		result = libfsapfs_check_volume_signature_wide(
		          wide_source,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsapfs_check_container_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_container_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		source_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#endif
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check container signature
		 */
		result = libfsapfs_check_container_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsapfs_check_container_signature_file_io_handle(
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
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test check container signature with data too small
	 */
	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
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

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check container signature with empty block
	 */
	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_check_volume_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_volume_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		source_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#endif
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check volume signature
		 */
		result = libfsapfs_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsapfs_check_volume_signature_file_io_handle(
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
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test check volume signature with data too small
	 */
	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_check_volume_signature_file_io_handle(
	          file_io_handle,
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

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check volume signature with empty block
	 */
	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_check_container_signature_file_io_handle and
 * libfsapfs_check_volume_signature_file_io_handle functions with in-memory data
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_signatures_memory(
     void )
{
	uint8_t container_data[ 64 ];
	uint8_t empty_data[ 64 ];
	uint8_t volume_data[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	if( memory_set(
	     container_data,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     volume_data,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     empty_data,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}
	container_data[ 32 ] = 'N';
	container_data[ 33 ] = 'X';
	container_data[ 34 ] = 'S';
	container_data[ 35 ] = 'B';

	volume_data[ 32 ] = 'A';
	volume_data[ 33 ] = 'P';
	volume_data[ 34 ] = 'S';
	volume_data[ 35 ] = 'B';

	/* Test container signature match (unopened handle)
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          container_data,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test volume signature match
	 */
	result = libbfio_memory_range_set(
	          file_io_handle,
	          volume_data,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test short buffer error cases
	 */
	result = libbfio_memory_range_set(
	          file_io_handle,
	          empty_data,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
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

	result = libfsapfs_check_volume_signature_file_io_handle(
	          file_io_handle,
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

	/* Test NULL handle error cases
	 */
	result = libfsapfs_check_container_signature_file_io_handle(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_check_volume_signature_file_io_handle(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_check_container_signature(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_check_container_signature(
	          "",
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_check_volume_signature(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_check_volume_signature(
	          "",
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the check signature functions with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_check_signature_failures(
     void )
{
#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int *attempts_before_fail[ 2 ];

	int function_index      = 0;
	int number_of_functions = 0;
	int test_number         = 0;
#endif
	libcerror_error_t *error = NULL;
	uint8_t *image           = NULL;
	int operation            = 0;
	int result               = 0;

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

	result = fsapfs_test_synthetic_image_write_file(
	          _SYSTEM_STRING( "fsapfs_test_support.tmp" ),
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_malloc_attempts_before_fail;
#if defined( OPTIMIZATION_DISABLED )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_memset_attempts_before_fail;
#endif
#endif
	/* The volume superblock is not at the start of the image
	 */
	for( operation = 0;
	     operation < 2;
	     operation++ )
	{
		result = ( operation == 0 ) ?
		          libfsapfs_check_container_signature( "fsapfs_test_support.tmp", &error ) :
		          libfsapfs_check_volume_signature( "fsapfs_test_support.tmp", &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 ( ( operation == 0 ) ? 1 : 0 ) );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
		for( function_index = 0;
		     function_index < number_of_functions;
		     function_index++ )
		{
			for( test_number = 0;
			     test_number < 1000;
			     test_number++ )
			{
				*( attempts_before_fail[ function_index ] ) = test_number;

				result = ( operation == 0 ) ?
				          libfsapfs_check_container_signature( "fsapfs_test_support.tmp", &error ) :
				          libfsapfs_check_volume_signature( "fsapfs_test_support.tmp", &error );

				if( *( attempts_before_fail[ function_index ] ) != -1 )
				{
					*( attempts_before_fail[ function_index ] ) = -1;

					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 ( ( operation == 0 ) ? 1 : 0 ) );

					break;
				}
				if( result == -1 )
				{
					FSAPFS_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );
				}
				else
				{
					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 ( ( operation == 0 ) ? 1 : 0 ) );
				}
				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
			}
			FSAPFS_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 1000 );
		}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */
	}
	memory_free(
	 image );

	remove(
	 "fsapfs_test_support.tmp" );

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
	remove(
	 "fsapfs_test_support.tmp" );

	return( 0 );
}

/* A file IO handle of which the functions can be made to fail
 */
typedef struct fsapfs_test_support_io_handle fsapfs_test_support_io_handle_t;

struct fsapfs_test_support_io_handle
{
	/* The data and its size
	 */
	const uint8_t *data;
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* The result of the is open and close functions
	 */
	int is_open_result;
	int close_result;
};

static int fsapfs_test_support_io_handle_open(
            intptr_t *io_handle FSAPFS_TEST_ATTRIBUTE_UNUSED,
            int access_flags FSAPFS_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error FSAPFS_TEST_ATTRIBUTE_UNUSED )
{
	FSAPFS_TEST_UNREFERENCED_PARAMETER( io_handle )
	FSAPFS_TEST_UNREFERENCED_PARAMETER( access_flags )
	FSAPFS_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

static int fsapfs_test_support_io_handle_close(
            intptr_t *io_handle,
            libcerror_error_t **error FSAPFS_TEST_ATTRIBUTE_UNUSED )
{
	FSAPFS_TEST_UNREFERENCED_PARAMETER( error )

	return( ( (fsapfs_test_support_io_handle_t *) io_handle )->close_result );
}

static ssize_t fsapfs_test_support_io_handle_read(
                intptr_t *io_handle,
                uint8_t *buffer,
                size_t size,
                libcerror_error_t **error FSAPFS_TEST_ATTRIBUTE_UNUSED )
{
	fsapfs_test_support_io_handle_t *test_io_handle = NULL;

	FSAPFS_TEST_UNREFERENCED_PARAMETER( error )

	test_io_handle = (fsapfs_test_support_io_handle_t *) io_handle;

	if( (size_t) test_io_handle->offset >= test_io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( test_io_handle->data_size - (size_t) test_io_handle->offset ) )
	{
		size = test_io_handle->data_size - (size_t) test_io_handle->offset;
	}
	memory_copy(
	 buffer,
	 &( test_io_handle->data[ test_io_handle->offset ] ),
	 size );

	test_io_handle->offset += size;

	return( (ssize_t) size );
}

static off64_t fsapfs_test_support_io_handle_seek_offset(
                intptr_t *io_handle,
                off64_t offset,
                int whence FSAPFS_TEST_ATTRIBUTE_UNUSED,
                libcerror_error_t **error FSAPFS_TEST_ATTRIBUTE_UNUSED )
{
	FSAPFS_TEST_UNREFERENCED_PARAMETER( whence )
	FSAPFS_TEST_UNREFERENCED_PARAMETER( error )

	( (fsapfs_test_support_io_handle_t *) io_handle )->offset = offset;

	return( offset );
}

static int fsapfs_test_support_io_handle_is_open(
            intptr_t *io_handle,
            libcerror_error_t **error FSAPFS_TEST_ATTRIBUTE_UNUSED )
{
	FSAPFS_TEST_UNREFERENCED_PARAMETER( error )

	return( ( (fsapfs_test_support_io_handle_t *) io_handle )->is_open_result );
}

static int fsapfs_test_support_io_handle_get_size(
            intptr_t *io_handle,
            size64_t *size,
            libcerror_error_t **error FSAPFS_TEST_ATTRIBUTE_UNUSED )
{
	FSAPFS_TEST_UNREFERENCED_PARAMETER( error )

	*size = ( (fsapfs_test_support_io_handle_t *) io_handle )->data_size;

	return( 1 );
}

/* Tests the functions that use a file IO handle of which the is open or close function fails
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_failing_file_io_handle(
     void )
{
	fsapfs_test_support_io_handle_t test_io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	uint8_t *image                   = NULL;
	int result                       = 0;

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

	test_io_handle.data           = image;
	test_io_handle.data_size      = FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE;
	test_io_handle.offset         = 0;
	test_io_handle.is_open_result = -1;
	test_io_handle.close_result   = 0;

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &test_io_handle,
	          NULL,
	          NULL,
	          &fsapfs_test_support_io_handle_open,
	          &fsapfs_test_support_io_handle_close,
	          &fsapfs_test_support_io_handle_read,
	          NULL,
	          &fsapfs_test_support_io_handle_seek_offset,
	          NULL,
	          &fsapfs_test_support_io_handle_is_open,
	          &fsapfs_test_support_io_handle_get_size,
	          0,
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

	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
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

	result = libfsapfs_check_volume_signature_file_io_handle(
	          file_io_handle,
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

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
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

	/* A file IO handle that is closed and cannot be closed again
	 */
	test_io_handle.is_open_result = 0;
	test_io_handle.close_result   = -1;

	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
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

	result = libfsapfs_check_volume_signature_file_io_handle(
	          file_io_handle,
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

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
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
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	test_io_handle.close_result = 0;

	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libcerror_error_t *error          = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	uint8_t *synthetic_image          = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int result                        = 0;

	while( ( option = fsapfs_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:p:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;

			case (system_integer_t) 'p':
				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fsapfs_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	FSAPFS_TEST_RUN(
	 "libfsapfs_get_version",
	 fsapfs_test_get_version );

	FSAPFS_TEST_RUN(
	 "libfsapfs_get_access_flags_read",
	 fsapfs_test_get_access_flags_read );

	FSAPFS_TEST_RUN(
	 "libfsapfs_get_codepage",
	 fsapfs_test_get_codepage );

	FSAPFS_TEST_RUN(
	 "libfsapfs_set_codepage",
	 fsapfs_test_set_codepage );

	FSAPFS_TEST_RUN(
	 "libfsapfs_check_signatures_memory",
	 fsapfs_test_check_signatures_memory );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source == NULL )
	{
		synthetic_image = (uint8_t *) memory_allocate(
		                               FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "synthetic_image",
		 synthetic_image );

		result = fsapfs_test_synthetic_image_build(
		          synthetic_image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fsapfs_test_synthetic_image_write_file(
		          _SYSTEM_STRING( "fsapfs_test_support.tmp" ),
		          synthetic_image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fsapfs_test_synthetic_image_write_file(
		          _SYSTEM_STRING( "fsapfs_test_support_vol.tmp" ),
		          &( synthetic_image[ 4 * 4096 ] ),
		          4096,
		          &error );

		memory_free(
		 synthetic_image );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_container_signature",
		 fsapfs_test_check_container_signature,
		 _SYSTEM_STRING( "fsapfs_test_support.tmp" ) );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_volume_signature",
		 fsapfs_test_check_volume_signature,
		 _SYSTEM_STRING( "fsapfs_test_support_vol.tmp" ) );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_container_signature_wide",
		 fsapfs_test_check_container_signature_wide,
		 _SYSTEM_STRING( "fsapfs_test_support.tmp" ) );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_volume_signature_wide",
		 fsapfs_test_check_volume_signature_wide,
		 _SYSTEM_STRING( "fsapfs_test_support_vol.tmp" ) );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_container_signature_file_io_handle",
		 fsapfs_test_check_container_signature_file_io_handle,
		 _SYSTEM_STRING( "fsapfs_test_support.tmp" ) );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_volume_signature_file_io_handle",
		 fsapfs_test_check_volume_signature_file_io_handle,
		 _SYSTEM_STRING( "fsapfs_test_support_vol.tmp" ) );

		remove( "fsapfs_test_support.tmp" );
		remove( "fsapfs_test_support_vol.tmp" );
	}
	else if( volume_offset == 0 )
	{
		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_container_signature",
		 fsapfs_test_check_container_signature,
		 source );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_volume_signature",
		 fsapfs_test_check_volume_signature,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_container_signature_wide",
		 fsapfs_test_check_container_signature_wide,
		 source );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_volume_signature_wide",
		 fsapfs_test_check_volume_signature_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_container_signature_file_io_handle",
		 fsapfs_test_check_container_signature_file_io_handle,
		 source );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_check_volume_signature_file_io_handle",
		 fsapfs_test_check_volume_signature_file_io_handle,
		 source );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	FSAPFS_TEST_RUN(
	 "libfsapfs_check_signature_failures",
	 fsapfs_test_check_signature_failures );

	FSAPFS_TEST_RUN(
	 "libfsapfs_failing_file_io_handle",
	 fsapfs_test_failing_file_io_handle );

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( EXIT_FAILURE );
}

