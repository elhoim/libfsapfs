/*
 * Encrypted synthetic APFS container image functions for testing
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

#if !defined( _FSAPFS_TEST_ENCRYPTED_IMAGE_H )
#define _FSAPFS_TEST_ENCRYPTED_IMAGE_H

#include <common.h>
#include <types.h>

#include "fsapfs_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* The functions use libcaes and libhmac directly, the Visual Studio builds
 * that import the libfsapfs DLL do not link the test programs with libcaes
 */
#if !defined( LIBFSAPFS_DLL_IMPORT ) || defined( __GNUC__ )
#define HAVE_FSAPFS_TEST_ENCRYPTED_IMAGE	1
#endif

#if defined( HAVE_FSAPFS_TEST_ENCRYPTED_IMAGE )

int fsapfs_test_encrypted_image_build(
     uint8_t *image,
     size_t image_size,
     uint32_t kek_flags,
     libcerror_error_t **error );

int fsapfs_test_encrypted_image_encrypt_container_key_bag(
     uint8_t *image,
     libcerror_error_t **error );

#endif /* defined( HAVE_FSAPFS_TEST_ENCRYPTED_IMAGE ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSAPFS_TEST_ENCRYPTED_IMAGE_H ) */
