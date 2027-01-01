/*
 * Library volume type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_encrypted_image.h"
#include "fsapfs_test_extern.h"
#include "fsapfs_test_functions.h"
#include "fsapfs_test_getopt.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libclocale.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_libuna.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_rwlock.h"
#include "fsapfs_test_synthetic_image.h"

#include "../libfsapfs/libfsapfs_io_handle.h"
#include "../libfsapfs/libfsapfs_volume.h"

#if !defined( LIBFSAPFS_HAVE_BFIO )

LIBFSAPFS_EXTERN \
int libfsapfs_container_open_file_io_handle(
     libfsapfs_container_t *container,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsapfs_error_t **error );

#endif /* !defined( LIBFSAPFS_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsapfs_test_volume generate verbose output
#define FSAPFS_TEST_VOLUME_VERBOSE
 */

#if !defined( LIBFSAPFS_HAVE_BFIO )

LIBFSAPFS_EXTERN \
int libfsapfs_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBFSAPFS_HAVE_BFIO ) */

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsapfs_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( TODO ) && defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
#if defined( TODO )

	/* TODO create file_io_handle of container
	 */

	result = libfsapfs_volume_initialize(
	          &volume,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( TODO ) */

	/* Test error cases
	 */
	result = libfsapfs_volume_initialize(
	          NULL,
	          NULL,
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

	volume = (libfsapfs_volume_t *) 0x12345678UL;

	result = libfsapfs_volume_initialize(
	          &volume,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	volume = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( TODO )

	/* TODO create file_io_handle of container
	 */

#if defined( HAVE_FSAPFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_volume_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_volume_initialize(
		          &volume,
		          NULL,
		          NULL,
		          NULL,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsapfs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
		/* Test libfsapfs_volume_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_volume_initialize(
		          &volume,
		          NULL,
		          NULL,
		          NULL,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsapfs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

#endif /* defined( TODO ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

/* Tests the libfsapfs_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_volume_free(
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

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_volume_set_utf8_password, libfsapfs_volume_set_utf16_password,
 * libfsapfs_volume_set_utf8_recovery_password and libfsapfs_volume_set_utf16_recovery_password functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_set_password(
     void )
{
	uint8_t embedded_nul_password[ 4 ];
	uint8_t raw_password[ 4 ];
	uint16_t utf16_password[ 4 ];

	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfsapfs_internal_volume_t *internal_volume = NULL;
	libfsapfs_io_handle_t *io_handle             = NULL;
	libfsapfs_volume_t *volume                   = NULL;
	int result                                   = 0;

	embedded_nul_password[ 0 ] = 'a';
	embedded_nul_password[ 1 ] = 0x00;
	embedded_nul_password[ 2 ] = 'b';
	embedded_nul_password[ 3 ] = 'c';

	raw_password[ 0 ] = 't';
	raw_password[ 1 ] = 'e';
	raw_password[ 2 ] = 's';
	raw_password[ 3 ] = 't';

	utf16_password[ 0 ] = 't';
	utf16_password[ 1 ] = 'e';
	utf16_password[ 2 ] = 's';
	utf16_password[ 3 ] = 't';

	/* Initialize test
	 */
	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_volume_initialize(
	          &volume,
	          io_handle,
	          file_io_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_volume = (libfsapfs_internal_volume_t *) volume;

	/* Test non-NUL-terminated and embedded-NUL UTF-8 passwords
	 */
	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          raw_password,
	          4,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "internal_volume->user_password_size",
	 internal_volume->user_password_size,
	 (size_t) 5 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          embedded_nul_password,
	          4,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "internal_volume->user_password_size",
	 internal_volume->user_password_size,
	 (size_t) 5 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          raw_password,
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

	/* Test UTF-16 password sizing and NULL handling
	 */
	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          4,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "internal_volume->user_password_size",
	 internal_volume->user_password_size,
	 (size_t) 5 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          NULL,
	          4,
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

	/* Test UTF-8 and UTF-16 recovery password sizing
	 */
	result = libfsapfs_volume_set_utf8_recovery_password(
	          volume,
	          embedded_nul_password,
	          4,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "internal_volume->recovery_password_size",
	 internal_volume->recovery_password_size,
	 (size_t) 5 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_volume_set_utf16_recovery_password(
	          volume,
	          utf16_password,
	          4,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "internal_volume->recovery_password_size",
	 internal_volume->recovery_password_size,
	 (size_t) 5 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	 "error",
	 error );

	result = libfsapfs_io_handle_free(
	          &io_handle,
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
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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

/* Tests volume getters, passwords, file entry lookups, snapshots, and error cases
 * using the synthetic APFS container image
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_synthetic(
     void )
{
	uint16_t utf16_buffer[ 64 ];
	uint16_t utf16_password[ 8 ]   = { 'p', 'a', 's', 's', 'w', 'o', 'r', 'd' };
	uint16_t utf16_path[ 10 ]      = { '/', 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };
	uint16_t utf16_missing[ 8 ]    = { '/', 'n', 'o', 'p', 'e', '.', 'x', 'y' };
	uint8_t identifier[ 16 ];
	uint8_t utf8_buffer[ 64 ];

	libbfio_handle_t *file_io_handle   = NULL;
	libcerror_error_t *error           = NULL;
	libfsapfs_container_t *container   = NULL;
	libfsapfs_file_entry_t *file_entry = NULL;
	libfsapfs_snapshot_t *snapshot     = NULL;
	libfsapfs_volume_t *volume         = NULL;
	uint8_t *image                     = NULL;
	size64_t size_64bit                = 0;
	size_t string_size                 = 0;
	uint64_t compat_flags              = 0;
	uint64_t entry_identifier          = 0;
	uint64_t incompat_flags            = 0;
	uint64_t ro_compat_flags           = 0;
	int count                          = 0;
	int result                         = 0;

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

	/* Test volume getters: valid + NULL / out-of-bounds error cases
	 */
	result = libfsapfs_volume_is_locked(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_unlock(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_size(
	          NULL,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_size(
	          volume,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_features_flags(
	          NULL,
	          &compat_flags,
	          &incompat_flags,
	          &ro_compat_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_features_flags(
	          volume,
	          NULL,
	          &incompat_flags,
	          &ro_compat_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_features_flags(
	          volume,
	          &compat_flags,
	          NULL,
	          &ro_compat_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_features_flags(
	          volume,
	          &compat_flags,
	          &incompat_flags,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_identifier(
	          volume,
	          identifier,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_identifier(
	          NULL,
	          identifier,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_identifier(
	          volume,
	          NULL,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_identifier(
	          volume,
	          identifier,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf8_name_size(
	          volume,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf8_name_size(
	          volume,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf8_name(
	          volume,
	          utf8_buffer,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_utf8_name(
	          NULL,
	          utf8_buffer,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf8_name(
	          volume,
	          NULL,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf8_name(
	          volume,
	          utf8_buffer,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf16_name_size(
	          volume,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf16_name_size(
	          volume,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf16_name(
	          volume,
	          utf16_buffer,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_utf16_name(
	          NULL,
	          utf16_buffer,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf16_name(
	          volume,
	          NULL,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_utf16_name(
	          volume,
	          utf16_buffer,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test password & recovery password setters (valid, overwrite, error cases)
	 */
	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "password",
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "newpass",
	          7,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf8_password(
	          NULL,
	          (uint8_t *) "password",
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          NULL,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "password",
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf16_password(
	          NULL,
	          utf16_password,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          NULL,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf8_recovery_password(
	          volume,
	          (uint8_t *) "AAAA-BBBB-CCCC-DDDD",
	          19,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf8_recovery_password(
	          volume,
	          (uint8_t *) "1111-2222-3333-4444",
	          19,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf8_recovery_password(
	          NULL,
	          (uint8_t *) "AAAA-BBBB",
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf8_recovery_password(
	          volume,
	          NULL,
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf16_recovery_password(
	          volume,
	          utf16_password,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf16_recovery_password(
	          NULL,
	          utf16_password,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_set_utf16_recovery_password(
	          volume,
	          NULL,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test next_file_entry_identifier, root_directory, get_file_entry_by_*, snapshots
	 */
	result = libfsapfs_volume_get_next_file_entry_identifier(
	          volume,
	          &entry_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_next_file_entry_identifier(
	          NULL,
	          &entry_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_next_file_entry_identifier(
	          volume,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &file_entry,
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

	result = libfsapfs_volume_get_root_directory(
	          NULL,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_root_directory(
	          volume,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          16,
	          &file_entry,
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

	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          9999,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_volume_get_file_entry_by_identifier(
	          NULL,
	          16,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          16,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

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

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/missing.txt",
	          12,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          NULL,
	          (uint8_t *) "/hello.txt",
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          NULL,
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/hello.txt",
	          10,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          10,
	          &file_entry,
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

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_missing,
	          8,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          NULL,
	          utf16_path,
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          NULL,
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          10,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_number_of_snapshots(
	          volume,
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

	result = libfsapfs_volume_get_number_of_snapshots(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_number_of_snapshots(
	          volume,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_snapshot_by_index(
	          volume,
	          0,
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_free(
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_snapshot_by_index(
	          NULL,
	          0,
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_snapshot_by_index(
	          volume,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_snapshot_by_index(
	          volume,
	          -1,
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_snapshot_by_index(
	          volume,
	          99,
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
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
	if( snapshot != NULL )
	{
		libfsapfs_snapshot_free(
		 &snapshot,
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
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Tests rwlock and memory fault injection paths on libfsapfs_volume
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_fault_injection(
     void )
{
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	uint16_t utf16_buf[ 64 ];
	uint8_t identifier[ 16 ];
	uint8_t utf8_buf[ 64 ];
#endif
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) || defined( HAVE_FSAPFS_TEST_MEMORY )
	uint16_t utf16_password[ 8 ] = { 'p', 'a', 's', 's', 'w', 'o', 'r', 'd' };
	uint16_t utf16_path[ 10 ]    = { '/', 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };
#endif

	libbfio_handle_t *file_io_handle   = NULL;
	libcerror_error_t *error           = NULL;
	libfsapfs_container_t *container   = NULL;
	libfsapfs_file_entry_t *file_entry = NULL;
	libfsapfs_snapshot_t *snapshot     = NULL;
	libfsapfs_volume_t *volume         = NULL;
	libfsapfs_volume_t *volume2        = NULL;
	uint8_t *image                     = NULL;
	int result                         = 0;

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	size64_t size_64bit                = 0;
	size_t string_size                 = 0;
	uint64_t compat_flags              = 0;
	uint64_t entry_id                  = 0;
	uint64_t incompat_flags            = 0;
	uint64_t ro_compat_flags           = 0;
	int count                          = 0;
	int mode                           = 0;
#endif

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) || defined( HAVE_FSAPFS_TEST_MEMORY )
	int test_number                    = 0;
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

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	for( mode = 0;
	     mode < 3;
	     mode++ )
	{
		for( test_number = 0;
		     test_number < 20;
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
					libfsapfs_volume_is_locked( volume, &error );
					break;
				case 1:
					libfsapfs_volume_unlock( volume, &error );
					break;
				case 2:
					libfsapfs_volume_get_size( volume, &size_64bit, &error );
					break;
				case 3:
					libfsapfs_volume_get_features_flags( volume, &compat_flags, &incompat_flags, &ro_compat_flags, &error );
					break;
				case 4:
					libfsapfs_volume_get_identifier( volume, identifier, 16, &error );
					break;
				case 5:
					libfsapfs_volume_get_utf8_name_size( volume, &string_size, &error );
					break;
				case 6:
					libfsapfs_volume_get_utf8_name( volume, utf8_buf, 64, &error );
					break;
				case 7:
					libfsapfs_volume_get_utf16_name_size( volume, &string_size, &error );
					break;
				case 8:
					libfsapfs_volume_get_utf16_name( volume, utf16_buf, 64, &error );
					break;
				case 9:
					libfsapfs_volume_set_utf8_password( volume, (uint8_t *) "pass", 4, &error );
					break;
				case 10:
					libfsapfs_volume_set_utf16_password( volume, utf16_password, 8, &error );
					break;
				case 11:
					libfsapfs_volume_set_utf8_recovery_password( volume, (uint8_t *) "AAAA-BBBB", 9, &error );
					break;
				case 12:
					libfsapfs_volume_set_utf16_recovery_password( volume, utf16_password, 8, &error );
					break;
				case 13:
					libfsapfs_volume_get_next_file_entry_identifier( volume, &entry_id, &error );
					break;
				case 14:
					libfsapfs_volume_get_root_directory( volume, &file_entry, &error );
					break;
				case 15:
					libfsapfs_volume_get_file_entry_by_identifier( volume, 16, &file_entry, &error );
					break;
				case 16:
					libfsapfs_volume_get_file_entry_by_utf8_path( volume, (uint8_t *) "/hello.txt", 10, &file_entry, &error );
					break;
				case 17:
					libfsapfs_volume_get_file_entry_by_utf16_path( volume, utf16_path, 10, &file_entry, &error );
					break;
				case 18:
					libfsapfs_volume_get_number_of_snapshots( volume, &count, &error );
					break;
				case 19:
					libfsapfs_volume_get_snapshot_by_index( volume, 0, &snapshot, &error );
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
			if( file_entry != NULL )
			{
				libfsapfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			if( snapshot != NULL )
			{
				libfsapfs_snapshot_free(
				 &snapshot,
				 NULL );
			}
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) */

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test malloc/memset/memcpy fail paths in volume open, password setters, file_entry & snapshot getters
	 */
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_container_get_volume_by_index(
		 container,
		 0,
		 &volume2,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( volume2 != NULL )
		{
			libfsapfs_volume_free(
			 &volume2,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Test malloc fail paths on internal_volume_get_file_system (via fresh volume2)
	 */
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		result = libfsapfs_container_get_volume_by_index(
		          container,
		          0,
		          &volume2,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_get_root_directory(
		 volume2,
		 &file_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		libfsapfs_volume_free(
		 &volume2,
		 NULL );
	}
	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_get_file_entry_by_identifier(
		 volume,
		 16,
		 &file_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_get_file_entry_by_utf8_path(
		 volume,
		 (uint8_t *) "/hello.txt",
		 10,
		 &file_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_get_file_entry_by_utf16_path(
		 volume,
		 utf16_path,
		 10,
		 &file_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_get_snapshot_by_index(
		 volume,
		 0,
		 &snapshot,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( snapshot != NULL )
		{
			libfsapfs_snapshot_free(
			 &snapshot,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf8_password( volume, (uint8_t *) "pass", 4, &error );
		fsapfs_test_malloc_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_memset_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf8_password( volume, (uint8_t *) "pass", 4, &error );
		fsapfs_test_memset_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_memcpy_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf8_password( volume, (uint8_t *) "pass", 4, &error );
		fsapfs_test_memcpy_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf16_password( volume, utf16_password, 8, &error );
		fsapfs_test_malloc_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_memset_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf16_password( volume, utf16_password, 8, &error );
		fsapfs_test_memset_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf8_recovery_password( volume, (uint8_t *) "AAAA-BBBB", 9, &error );
		fsapfs_test_malloc_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_memset_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf8_recovery_password( volume, (uint8_t *) "AAAA-BBBB", 9, &error );
		fsapfs_test_memset_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_memcpy_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf8_recovery_password( volume, (uint8_t *) "AAAA-BBBB", 9, &error );
		fsapfs_test_memcpy_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf16_recovery_password( volume, utf16_password, 8, &error );
		fsapfs_test_malloc_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
		fsapfs_test_memset_attempts_before_fail = test_number;
		libfsapfs_volume_set_utf16_recovery_password( volume, utf16_password, 8, &error );
		fsapfs_test_memset_attempts_before_fail = -1;
		if( error != NULL )
		{
			libcerror_error_free( &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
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
	if( snapshot != NULL )
	{
		libfsapfs_snapshot_free(
		 &snapshot,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume2 != NULL )
	{
		libfsapfs_volume_free(
		 &volume2,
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

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

#define FSAPFS_TEST_VOLUME_NUMBER_OF_PASSWORD_TYPES	4

/* Sets a password of the volume
 * Password types: 0: UTF-8 user, 1: UTF-16 user, 2: UTF-8 recovery, 3: UTF-16 recovery
 * Returns the result of the set password function
 */
static int fsapfs_test_volume_set_password_by_type(
            libfsapfs_volume_t *volume,
            int password_type,
            const char *password,
            size_t password_length,
            libcerror_error_t **error )
{
	uint16_t utf16_password[ 16 ];

	size_t password_index = 0;

	for( password_index = 0;
	     password_index < password_length;
	     password_index++ )
	{
		utf16_password[ password_index ] = (uint16_t) password[ password_index ];
	}
	switch( password_type )
	{
		case 0:
			return( libfsapfs_volume_set_utf8_password(
			         volume, (uint8_t *) password, password_length, error ) );

		case 1:
			return( libfsapfs_volume_set_utf16_password(
			         volume, utf16_password, password_length, error ) );

		case 2:
			return( libfsapfs_volume_set_utf8_recovery_password(
			         volume, (uint8_t *) password, password_length, error ) );
	}
	return( libfsapfs_volume_set_utf16_recovery_password(
	         volume, utf16_password, password_length, error ) );
}

/* Opens the encrypted image, unlocks the volume and reads the file and extended attribute data
 * If attempts_before_fail is not NULL it is set to test_number before the volume is opened
 * Returns 1 if successful, 0 if the volume could not be unlocked or -1 on error
 */
static int fsapfs_test_volume_unlock_and_read(
            uint8_t *image,
            int password_type,
            const char *password,
            int *attempts_before_fail,
            int test_number,
            int *consumed,
            libcerror_error_t **error )
{
	uint8_t data[ 32 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	int result                                         = -1;
	int unlock_result                                  = 0;

	*consumed = 0;

	if( ( fsapfs_test_open_file_io_handle(
	       &file_io_handle,
	       image,
	       FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	       error ) != 1 )
	 || ( libfsapfs_container_initialize(
	       &container,
	       error ) != 1 )
	 || ( libfsapfs_container_open_file_io_handle(
	       container,
	       file_io_handle,
	       LIBFSAPFS_OPEN_READ,
	       error ) != 1 ) )
	{
		goto on_exit;
	}
	if( attempts_before_fail != NULL )
	{
		*attempts_before_fail = test_number;
	}
	if( ( libfsapfs_container_get_volume_by_index(
	       container,
	       0,
	       &volume,
	       error ) != 1 )
	 || ( libfsapfs_volume_is_locked(
	       volume,
	       error ) != 1 )
	 || ( fsapfs_test_volume_set_password_by_type(
	       volume,
	       password_type,
	       password,
	       narrow_string_length(
	        password ),
	       error ) != 1 ) )
	{
		goto on_exit;
	}
	unlock_result = libfsapfs_volume_unlock(
	                 volume,
	                 error );

	if( unlock_result != 1 )
	{
		result = unlock_result;

		goto on_exit;
	}
	if( ( libfsapfs_volume_is_locked(
	       volume,
	       error ) != 0 )
	 || ( libfsapfs_volume_get_file_entry_by_utf8_path(
	       volume,
	       (uint8_t *) "/hello.txt",
	       10,
	       &file_entry,
	       error ) != 1 )
	 || ( libfsapfs_file_entry_read_buffer_at_offset(
	       file_entry,
	       data,
	       13,
	       0,
	       error ) != 13 )
	 || ( memory_compare(
	       data,
	       "Hello, APFS!\n",
	       13 ) != 0 )
	 || ( libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	       file_entry,
	       (uint8_t *) "com.test.stream",
	       15,
	       &extended_attribute,
	       error ) != 1 )
	 || ( libfsapfs_extended_attribute_read_buffer_at_offset(
	       extended_attribute,
	       data,
	       16,
	       0,
	       error ) != 16 )
	 || ( memory_compare(
	       data,
	       "StreamXattrData!",
	       16 ) != 0 ) )
	{
		goto on_exit;
	}
	result = 1;

on_exit:
	if( attempts_before_fail != NULL )
	{
		*consumed             = ( *attempts_before_fail == -1 );
		*attempts_before_fail = -1;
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

/* Tests unlocking an encrypted volume
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_unlock_encrypted(
     void )
{
	uint32_t kek_flags[ 3 ]  = { 0, 2, 0 };

	int *attempts_before_fail[ 3 ];

	libcerror_error_t *error = NULL;
	uint8_t *image           = NULL;
	int consumed             = 0;
	int flags_index          = 0;
	int function_index       = 0;
	int number_of_functions  = 0;
	int password_type        = 0;
	int result               = 0;
	int test_number          = 0;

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

	/* Test regular cases with AES-256 and AES-128 key wrapping and with an encrypted
	 * container key bag
	 */
	for( flags_index = 0;
	     flags_index < 3;
	     flags_index++ )
	{
		result = fsapfs_test_encrypted_image_build(
		          image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
		          kek_flags[ flags_index ],
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( flags_index == 2 )
		{
			result = fsapfs_test_encrypted_image_encrypt_container_key_bag(
			          image,
			          &error );

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		for( password_type = 0;
		     password_type < FSAPFS_TEST_VOLUME_NUMBER_OF_PASSWORD_TYPES;
		     password_type++ )
		{
			result = fsapfs_test_volume_unlock_and_read(
			          image,
			          password_type,
			          "password",
			          NULL,
			          0,
			          &consumed,
			          &error );

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSAPFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			/* A wrong password does not unlock the volume
			 */
			result = fsapfs_test_volume_unlock_and_read(
			          image,
			          password_type,
			          "wrong",
			          NULL,
			          0,
			          &consumed,
			          &error );

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			FSAPFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		/* Test error cases with a read/write lock function failing at every call
		 */
		for( function_index = 0;
		     function_index < number_of_functions;
		     function_index++ )
		{
			for( test_number = 0;
			     test_number < 10000;
			     test_number++ )
			{
				result = fsapfs_test_volume_unlock_and_read(
				          image,
				          0,
				          "password",
				          attempts_before_fail[ function_index ],
				          test_number,
				          &consumed,
				          &error );

				if( result != 1 )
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
			 1 );
		}
	}
	/* Test error cases with damaged key bags
	 */
	image[ ( 14 * 4096 ) + 20 ] ^= 0xff;

	result = fsapfs_test_volume_unlock_and_read(
	          image,
	          0,
	          "password",
	          NULL,
	          0,
	          &consumed,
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

	result = fsapfs_test_encrypted_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	image[ ( 11 * 4096 ) + 20 ] ^= 0xff;

	result = fsapfs_test_volume_unlock_and_read(
	          image,
	          0,
	          "password",
	          NULL,
	          0,
	          &consumed,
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

/* Tests functions on a volume that is not in the expected state and volume superblock values
 * that are not supported
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_states(
     void )
{
	/* Values in the volume object map and superblock that are not supported: missing object map
	 * block number, missing object map B-tree block number, missing file system root object identifier
	 */
	int damaged_offsets[ 3 ] = {
		4 * 4096 + 128, 5 * 4096 + 48, 4 * 4096 + 136 };

	uint16_t utf16_path[ 2 ]                          = { '/', 0 };

	uint8_t uuid[ 16 ];
	intptr_t **members[ 7 ];

	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfsapfs_container_t *container             = NULL;
	libfsapfs_file_entry_t *file_entry           = NULL;
	libfsapfs_internal_volume_t *internal_volume = NULL;
	libfsapfs_io_handle_t *io_handle             = NULL;
	libfsapfs_snapshot_t *snapshot               = NULL;
	libfsapfs_volume_t *volume                   = NULL;
	uint8_t *image                               = NULL;
	uint64_t compatible_flags                    = 0;
	uint64_t incompatible_flags                  = 0;
	uint64_t read_only_flags                     = 0;
	int result                                   = 0;
	int test_number                              = 0;

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test initialize without IO handle and file IO handle
	 */
	result = libfsapfs_volume_initialize(
	          &volume,
	          NULL,
	          file_io_handle,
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

	result = libfsapfs_volume_initialize(
	          &volume,
	          io_handle,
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

	result = libfsapfs_volume_initialize(
	          &volume,
	          io_handle,
	          file_io_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfsapfs_internal_volume_t *) volume;

	/* Test functions on a volume that was not opened
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		switch( test_number )
		{
			case 0:
				result = libfsapfs_volume_get_features_flags(
				          volume, &compatible_flags, &incompatible_flags, &read_only_flags, &error );
				break;

			case 1:
				result = libfsapfs_volume_get_identifier(
				          volume, uuid, 16, &error );
				break;

			case 2:
				result = libfsapfs_volume_get_root_directory(
				          volume, &file_entry, &error );
				break;

			case 3:
				result = libfsapfs_volume_get_file_entry_by_identifier(
				          volume, 2, &file_entry, &error );
				break;

			case 4:
				result = libfsapfs_volume_get_file_entry_by_utf8_path(
				          volume, (uint8_t *) "/", 1, &file_entry, &error );
				break;

			case 5:
				result = libfsapfs_volume_get_file_entry_by_utf16_path(
				          volume, utf16_path, 1, &file_entry, &error );
				break;

			case 6:
				result = libfsapfs_internal_volume_unlock(
				          internal_volume, &error );
				break;

			case 7:
				result = libfsapfs_internal_volume_get_file_system(
				          internal_volume, &error );
				break;
		}
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test the internal functions with invalid arguments
	 */
	result = libfsapfs_internal_volume_open_read(
	          NULL,
	          file_io_handle,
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

	result = libfsapfs_internal_volume_close(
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

	result = libfsapfs_internal_volume_unlock(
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

	result = libfsapfs_internal_volume_get_file_system(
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

	internal_volume->io_handle = NULL;

	result = libfsapfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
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

	result = libfsapfs_internal_volume_close(
	          internal_volume,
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

	internal_volume->io_handle = io_handle;

	/* The read function requires that no values are set
	 */
	members[ 0 ] = (intptr_t **) &( internal_volume->superblock );
	members[ 1 ] = (intptr_t **) &( internal_volume->container_data_block_vector );
	members[ 2 ] = (intptr_t **) &( internal_volume->object_map_btree );
	members[ 3 ] = (intptr_t **) &( internal_volume->snapshot_metadata_tree );
	members[ 4 ] = (intptr_t **) &( internal_volume->key_bag );
	members[ 5 ] = (intptr_t **) &( internal_volume->encryption_context );
	members[ 6 ] = (intptr_t **) &( internal_volume->file_system_data_block_vector );

	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		*( members[ test_number ] ) = (intptr_t *) 0x12345678UL;

		result = libfsapfs_internal_volume_open_read(
		          internal_volume,
		          file_io_handle,
		          0,
		          &error );

		*( members[ test_number ] ) = NULL;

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
	result = libfsapfs_volume_free(
	          &volume,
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

	result = libfsapfs_io_handle_free(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	/* Test error cases with unsupported values
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = fsapfs_test_synthetic_image_build(
		          image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		image[ damaged_offsets[ test_number ] ]     = 0;
		image[ damaged_offsets[ test_number ] + 1 ] = 0;

		fsapfs_test_synthetic_image_set_block_checksum(
		 &( image[ damaged_offsets[ test_number ] & ~( 4095 ) ] ) );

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
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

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
	}
	/* Test functions that require an unlocked volume and an empty output value on an
	 * encrypted volume
	 */
	result = fsapfs_test_encrypted_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          0,
	          &error );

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

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		switch( test_number )
		{
			case 0:
				result = libfsapfs_volume_get_file_entry_by_identifier(
				          volume, 2, &file_entry, &error );
				break;

			case 1:
				result = libfsapfs_volume_get_file_entry_by_utf8_path(
				          volume, (uint8_t *) "/", 1, &file_entry, &error );
				break;

			case 2:
				result = libfsapfs_volume_get_file_entry_by_utf16_path(
				          volume, utf16_path, 1, &file_entry, &error );
				break;
		}
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "password",
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_unlock(
	          volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry = (libfsapfs_file_entry_t *) 0x12345678UL;

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/",
	          1,
	          &file_entry,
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

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          1,
	          &file_entry,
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

	snapshot = (libfsapfs_snapshot_t *) 0x12345678UL;

	result = libfsapfs_volume_get_snapshot_by_index(
	          volume,
	          0,
	          &snapshot,
	          &error );

	snapshot = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Opens the volume of an image
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_volume_open_image(
            uint8_t *image,
            libbfio_handle_t **file_io_handle,
            libfsapfs_container_t **container,
            libfsapfs_volume_t **volume,
            libcerror_error_t **error )
{
	if( ( fsapfs_test_open_file_io_handle(
	       file_io_handle,
	       image,
	       FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	       error ) != 1 )
	 || ( libfsapfs_container_initialize(
	       container,
	       error ) != 1 )
	 || ( libfsapfs_container_open_file_io_handle(
	       *container,
	       *file_io_handle,
	       LIBFSAPFS_OPEN_READ,
	       error ) != 1 )
	 || ( libfsapfs_container_get_volume_by_index(
	       *container,
	       0,
	       volume,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests unlocking a locked volume on demand and setting passwords that are not valid
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_encrypted_states(
     void )
{
	uint16_t empty_utf16_password[ 1 ]              = { 0 };

	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfsapfs_container_t *container             = NULL;
	libfsapfs_file_entry_t *file_entry           = NULL;
	libfsapfs_internal_volume_t *internal_volume = NULL;
	libfsapfs_volume_t *volume                   = NULL;
	uint8_t *image                               = NULL;
	int result                                   = 0;

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_encrypted_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A locked volume without password does not provide the root directory
	 */
	result = fsapfs_test_volume_open_image(
	          image,
	          &file_io_handle,
	          &container,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfsapfs_internal_volume_t *) volume;

	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &file_entry,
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

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	result = fsapfs_test_volume_open_image(
	          image,
	          &file_io_handle,
	          &container,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfsapfs_internal_volume_t *) volume;

	/* With the password the volume is unlocked when the root directory is requested
	 */
	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "password",
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &file_entry,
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

	/* Test passwords that are empty or of which the length is out of bounds
	 */
	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          empty_utf16_password,
	          1,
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

	result = libfsapfs_volume_set_utf16_recovery_password(
	          volume,
	          empty_utf16_password,
	          1,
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

	result = libfsapfs_volume_set_utf8_recovery_password(
	          volume,
	          (uint8_t *) "password",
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

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	/* A volume key bag extent without blocks is not supported, the extent is the first entry
	 * of the container key bag in block 11
	 */
	memory_set(
	 &( image[ ( 11 * 4096 ) + 48 + 24 + 8 ] ),
	 0,
	 8 );

	fsapfs_test_synthetic_image_set_block_checksum(
	 &( image[ 11 * 4096 ] ) );

	result = fsapfs_test_volume_open_image(
	          image,
	          &file_io_handle,
	          &container,
	          &volume,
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

	/* A volume key bag extent of an unsupported size, the data size of the first entry of the
	 * container key bag is stored at offset 18
	 */
	result = fsapfs_test_encrypted_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	image[ ( 11 * 4096 ) + 48 + 18 ] = 15;

	fsapfs_test_synthetic_image_set_block_checksum(
	 &( image[ 11 * 4096 ] ) );

	result = fsapfs_test_volume_open_image(
	          image,
	          &file_io_handle,
	          &container,
	          &volume,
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

	/* An unencrypted volume does not need to be unlocked
	 */
	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_volume_open_image(
	          image,
	          &file_io_handle,
	          &container,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfsapfs_internal_volume_t *) volume;

	result = libfsapfs_internal_volume_unlock(
	          internal_volume,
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

#if defined( HAVE_FSAPFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests replacing and clearing passwords with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_volume_password_memory_failures(
     void )
{
	int *attempts_before_fail[ 3 ] = {
		&fsapfs_test_malloc_attempts_before_fail,
		&fsapfs_test_memset_attempts_before_fail,
		&fsapfs_test_memcpy_attempts_before_fail };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	libfsapfs_volume_t *volume       = NULL;
	uint8_t *image                   = NULL;
	int result                       = 0;
	int test_number                  = 0;
	int function_index               = 0;
	int password_type                = 0;

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_encrypted_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( password_type = 0;
	     password_type < 4;
	     password_type++ )
	{
		for( function_index = 0;
		     function_index < 3;
		     function_index++ )
		{
			for( test_number = 0;
			     test_number < 100;
			     test_number++ )
			{
				result = fsapfs_test_volume_open_image(
				          image,
				          &file_io_handle,
				          &container,
				          &volume,
				          &error );

				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				/* The password that is set first is replaced by the next one
				 */
				result = fsapfs_test_volume_set_password_by_type(
				          volume,
				          password_type,
				          "password",
				          8,
				          &error );

				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*( attempts_before_fail[ function_index ] ) = test_number;

				result = fsapfs_test_volume_set_password_by_type(
				          volume,
				          password_type,
				          "password",
				          8,
				          &error );

				if( *( attempts_before_fail[ function_index ] ) != -1 )
				{
					*( attempts_before_fail[ function_index ] ) = -1;

					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					test_number = 100;
				}
				else if( result != 1 )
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
				result = libfsapfs_volume_free(
				          &volume,
				          &error );

				FSAPFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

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
			}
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

#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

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
	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libfsapfs_volume_t *volume          = NULL;
	system_character_t *option_offset   = NULL;
/* TODO
	system_character_t *option_password = NULL;
*/
	system_character_t *source          = NULL;
	system_integer_t option             = 0;
	size_t string_length                = 0;
	off64_t volume_offset               = 0;
	int result                          = 0;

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
/* TODO
				option_password = optarg;
*/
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
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSAPFS_TEST_VOLUME_VERBOSE )
	libfsapfs_notify_set_verbose(
	 1 );
	libfsapfs_notify_set_stream(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_initialize",
	 fsapfs_test_volume_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_free",
	 fsapfs_test_volume_free );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_unlock_encrypted",
	 fsapfs_test_volume_unlock_encrypted );

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_states",
	 fsapfs_test_volume_states );

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_encrypted_states",
	 fsapfs_test_volume_encrypted_states );

#if defined( HAVE_FSAPFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_password_memory_failures",
	 fsapfs_test_volume_password_memory_failures );

#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_synthetic",
	 fsapfs_test_volume_synthetic );

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_fault_injection",
	 fsapfs_test_volume_fault_injection );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	FSAPFS_TEST_RUN(
	 "libfsapfs_volume_set_password",
	 fsapfs_test_volume_set_password );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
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

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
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

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		/* Initialize test
		 */
/* TODO get first volume from container
 */

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

		/* TODO: add tests for libfsapfs_internal_volume_open_read
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

		/* TODO add tests for libfsapfs_volume_get_identifier
		 */

		/* TODO add tests for libfsapfs_volume_get_utf8_name_size
		 */

		/* TODO add tests for libfsapfs_volume_get_utf8_name
		 */

		/* TODO add tests for libfsapfs_volume_get_utf16_name_size
		 */

		/* TODO add tests for libfsapfs_volume_get_utf16_name
		 */

		/* Clean up
		 */
		result = libfsapfs_volume_free(
		          &volume,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
	         "volume",
	         volume );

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
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

