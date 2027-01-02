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

#include <common.h>
#include <byte_stream.h>
#include <memory.h>
#include <types.h>

#include "fsapfs_test_encrypted_image.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_synthetic_image.h"

#include "../libfsapfs/libfsapfs_libcaes.h"
#include "../libfsapfs/libfsapfs_libhmac.h"

#if defined( HAVE_FSAPFS_TEST_ENCRYPTED_IMAGE )

/* The volume identifier of the synthetic image
 */
const uint8_t fsapfs_test_encrypted_image_volume_identifier[ 16 ] = {
	0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf };

/* The PBKDF2 salt: 0x10 ... 0x1f, used with 2 iterations and the password "password"
 */
const uint8_t fsapfs_test_encrypted_image_salt[ 16 ] = {
	0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };

/* The volume key 0x40 ... 0x5f wrapped (RFC 3394) with the AES-256 key derived from the password
 */
const uint8_t fsapfs_test_encrypted_image_wrapped_volume_key_aes_256[ 40 ] = {
	0xb8, 0x76, 0xcf, 0x93, 0x15, 0x3c, 0x9f, 0x59, 0x37, 0xdc, 0x26, 0xc2, 0x27, 0x05, 0x4c, 0x3b,
	0x80, 0x4d, 0x77, 0x61, 0x6d, 0x4c, 0x53, 0x94, 0x35, 0xa2, 0xcb, 0xb3, 0x48, 0x25, 0x2c, 0x7b,
	0x4a, 0x48, 0xda, 0xbc, 0x64, 0xd8, 0x5b, 0x98 };

/* The volume master key 0x60 ... 0x7f wrapped with the volume key
 */
const uint8_t fsapfs_test_encrypted_image_wrapped_master_key_aes_256[ 40 ] = {
	0x83, 0x8f, 0xd5, 0xa6, 0xe2, 0x63, 0xfb, 0xd3, 0xa5, 0x63, 0xe6, 0x78, 0xbf, 0x04, 0xe1, 0x0c,
	0xeb, 0x8e, 0x92, 0x14, 0x06, 0xbd, 0xd4, 0xc5, 0x3e, 0x48, 0x6a, 0xfe, 0xb4, 0x1c, 0x73, 0xd1,
	0x0e, 0x56, 0x5e, 0xad, 0xc4, 0x25, 0x15, 0xb4 };

/* The first 16 bytes of the volume key wrapped with the AES-128 key derived from the password
 */
const uint8_t fsapfs_test_encrypted_image_wrapped_volume_key_aes_128[ 24 ] = {
	0xe5, 0xbf, 0x2d, 0x98, 0xa2, 0x87, 0x6a, 0x23, 0x69, 0x47, 0x78, 0xb4, 0x8b, 0x96, 0x42, 0xc0,
	0x70, 0x97, 0x4b, 0xd2, 0x43, 0x5d, 0x9a, 0xe5 };

/* The first 16 bytes of the volume master key wrapped with the AES-128 volume key
 */
const uint8_t fsapfs_test_encrypted_image_wrapped_master_key_aes_128[ 24 ] = {
	0x2c, 0xd5, 0x3d, 0x6a, 0x64, 0xb3, 0x5f, 0x89, 0xdb, 0x18, 0xe3, 0x89, 0xf3, 0xc9, 0xee, 0x28,
	0x55, 0x8f, 0x82, 0x2e, 0x7c, 0x18, 0x15, 0x33 };

/* Encrypts data with AES-128-XTS in 512-byte sectors
 * AES-ECB is used since not all implementations support XTS with the key equal to the tweak key
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_encrypted_image_encrypt(
            const uint8_t *key,
            const uint8_t *tweak_key,
            uint8_t *data,
            size_t data_size,
            uint64_t sector_number,
            libcerror_error_t **error )
{
	uint8_t block[ 16 ];
	uint8_t tweak[ 16 ];

	libcaes_context_t *context       = NULL;
	libcaes_context_t *tweak_context = NULL;
	size_t data_offset               = 0;
	size_t byte_index                = 0;
	uint8_t carry                    = 0;
	uint8_t next_carry               = 0;
	int result                       = -1;

	if( ( libcaes_context_initialize(
	       &context,
	       error ) != 1 )
	 || ( libcaes_context_initialize(
	       &tweak_context,
	       error ) != 1 )
	 || ( libcaes_context_set_key(
	       context,
	       LIBCAES_CRYPT_MODE_ENCRYPT,
	       key,
	       128,
	       error ) != 1 )
	 || ( libcaes_context_set_key(
	       tweak_context,
	       LIBCAES_CRYPT_MODE_ENCRYPT,
	       tweak_key,
	       128,
	       error ) != 1 ) )
	{
		goto on_exit;
	}
	for( data_offset = 0;
	     data_offset < data_size;
	     data_offset += 16 )
	{
		if( ( data_offset % 512 ) == 0 )
		{
			if( memory_set(
			     tweak,
			     0,
			     16 ) == NULL )
			{
				goto on_exit;
			}
			byte_stream_copy_from_uint64_little_endian(
			 tweak,
			 sector_number );

			if( libcaes_crypt_ecb(
			     tweak_context,
			     LIBCAES_CRYPT_MODE_ENCRYPT,
			     tweak,
			     16,
			     tweak,
			     16,
			     error ) != 1 )
			{
				goto on_exit;
			}
			sector_number++;
		}
		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			block[ byte_index ] = data[ data_offset + byte_index ] ^ tweak[ byte_index ];
		}
		if( libcaes_crypt_ecb(
		     context,
		     LIBCAES_CRYPT_MODE_ENCRYPT,
		     block,
		     16,
		     block,
		     16,
		     error ) != 1 )
		{
			goto on_exit;
		}
		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			data[ data_offset + byte_index ] = block[ byte_index ] ^ tweak[ byte_index ];
		}
		/* Multiply the tweak by x in GF(2^128)
		 */
		carry = 0;

		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			next_carry          = (uint8_t) ( tweak[ byte_index ] >> 7 );
			tweak[ byte_index ] = (uint8_t) ( ( tweak[ byte_index ] << 1 ) | carry );
			carry               = next_carry;
		}
		if( carry != 0 )
		{
			tweak[ 0 ] ^= 0x87;
		}
	}
	result = 1;

on_exit:
	if( tweak_context != NULL )
	{
		libcaes_context_free(
		 &tweak_context,
		 NULL );
	}
	if( context != NULL )
	{
		libcaes_context_free(
		 &context,
		 NULL );
	}
	return( result );
}

/* Appends a key bag entry, aligned to 16 bytes
 */
static void fsapfs_test_encrypted_image_add_entry(
             uint8_t *block,
             size_t *block_offset,
             uint16_t entry_type,
             const uint8_t *entry_data,
             uint16_t entry_data_size )
{
	memory_copy(
	 &( block[ *block_offset ] ),
	 fsapfs_test_encrypted_image_volume_identifier,
	 16 );

	byte_stream_copy_from_uint16_little_endian(
	 &( block[ *block_offset + 16 ] ),
	 entry_type );

	byte_stream_copy_from_uint16_little_endian(
	 &( block[ *block_offset + 18 ] ),
	 entry_data_size );

	memory_copy(
	 &( block[ *block_offset + 24 ] ),
	 entry_data,
	 entry_data_size );

	*block_offset += 24 + entry_data_size;
	*block_offset  = ( *block_offset + 15 ) & ~( (size_t) 15 );
}

/* Writes a key encrypted key object, with the DER like encoding of the key bag
 * Returns the size of the object
 */
static uint16_t fsapfs_test_encrypted_image_set_kek(
                 uint8_t *data,
                 uint32_t kek_flags,
                 const uint8_t *wrapped_key )
{
	uint8_t hmac_attribute[ 2 ]       = { 0x81, 32 };
	uint8_t identifier_attribute[ 2 ] = { 0x81, 16 };
	uint8_t metadata_attribute[ 2 ]   = { 0x82, 8 };
	uint8_t wrapped_attribute[ 2 ]    = { 0x83, 40 };
	uint8_t iterations_attribute[ 3 ] = { 0x84, 1, 2 };
	uint8_t salt_attribute[ 2 ]       = { 0x85, 16 };

	/* The object (tag 0x30) contains the HMAC and the wrapped KEK object (tag 0xa3)
	 */
	data[ 0 ] = 0x30;
	data[ 1 ] = 0x81;
	data[ 2 ] = 34 + 3 + 99;

	memory_copy(
	 &( data[ 3 ] ),
	 hmac_attribute,
	 2 );

	data[ 37 ] = 0xa3;
	data[ 38 ] = 0x81;
	data[ 39 ] = 99;

	memory_copy(
	 &( data[ 40 ] ),
	 identifier_attribute,
	 2 );
	memory_copy(
	 &( data[ 42 ] ),
	 fsapfs_test_encrypted_image_volume_identifier,
	 16 );
	memory_copy(
	 &( data[ 58 ] ),
	 metadata_attribute,
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 60 ] ),
	 kek_flags );
	memory_copy(
	 &( data[ 68 ] ),
	 wrapped_attribute,
	 2 );
	memory_copy(
	 &( data[ 70 ] ),
	 wrapped_key,
	 ( kek_flags == 2 ) ? 24 : 40 );
	memory_copy(
	 &( data[ 110 ] ),
	 iterations_attribute,
	 3 );
	memory_copy(
	 &( data[ 113 ] ),
	 salt_attribute,
	 2 );
	memory_copy(
	 &( data[ 115 ] ),
	 fsapfs_test_encrypted_image_salt,
	 16 );

	/* The remaining bytes of the wrapped KEK object are 0, which ends its attributes
	 */
	return( 3 + 34 + 3 + 99 );
}

/* Builds the synthetic image with an encrypted volume
 * The password is "password", the KEK flags are 0 for AES-256 or 2 for AES-128 key wrapping
 * Block 11 contains the (unencrypted) container key bag and block 14 the volume key bag
 * The file system B-tree and the file data are encrypted
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_encrypted_image_build(
     uint8_t *image,
     size_t image_size,
     uint32_t kek_flags,
     libcerror_error_t **error )
{
	uint8_t hash[ 32 ];
	uint8_t hash_input[ 32 ];
	uint8_t kek_data[ 160 ];
	uint8_t key_data[ 32 ];
	uint8_t extent_data[ 16 ];

	const uint8_t *wrapped_master_key = NULL;
	const uint8_t *wrapped_volume_key = NULL;
	const uint8_t *tweak_key          = NULL;
	uint8_t *block                    = NULL;
	size_t block_offset               = 0;
	size_t byte_index                 = 0;
	uint16_t kek_data_size            = 0;

	if( fsapfs_test_synthetic_image_build(
	     image,
	     image_size ) != 1 )
	{
		return( -1 );
	}
	for( byte_index = 0;
	     byte_index < 32;
	     byte_index++ )
	{
		key_data[ byte_index ] = (uint8_t) ( 0x60 + byte_index );
	}
	if( kek_flags == 2 )
	{
		wrapped_volume_key = fsapfs_test_encrypted_image_wrapped_volume_key_aes_128;
		wrapped_master_key = fsapfs_test_encrypted_image_wrapped_master_key_aes_128;

		/* The tweak key is the SHA-256 of the key and the identifier of the wrapped master key
		 */
		if( ( memory_copy(
		       hash_input,
		       key_data,
		       16 ) == NULL )
		 || ( memory_copy(
		       &( hash_input[ 16 ] ),
		       fsapfs_test_encrypted_image_volume_identifier,
		       16 ) == NULL ) )
		{
			return( -1 );
		}
		if( libhmac_sha256_calculate(
		     hash_input,
		     32,
		     hash,
		     32,
		     error ) != 1 )
		{
			return( -1 );
		}
		tweak_key = hash;
	}
	else
	{
		wrapped_volume_key = fsapfs_test_encrypted_image_wrapped_volume_key_aes_256;
		wrapped_master_key = fsapfs_test_encrypted_image_wrapped_master_key_aes_256;
		tweak_key          = &( key_data[ 16 ] );
	}
	/* The container superblock refers to the container key bag
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image[ 1296 ] ),
	 (uint64_t) 11 );
	byte_stream_copy_from_uint64_little_endian(
	 &( image[ 1304 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 image );

	/* Clear the unencrypted volume flag
	 */
	block = &( image[ 4 * 4096 ] );

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 264 ] ),
	 (uint64_t) 0 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 block );

	/* The container key bag with the extent of the volume key bag and the wrapped volume master key
	 */
	block = &( image[ 11 * 4096 ] );

	memory_copy(
	 &( block[ 24 ] ),
	 "syek",
	 4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 32 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 34 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 36 ] ),
	 (uint32_t) 512 );

	block_offset = 48;

	memory_set(
	 extent_data,
	 0,
	 16 );
	extent_data[ 0 ] = 14;
	extent_data[ 8 ] = 1;

	fsapfs_test_encrypted_image_add_entry(
	 block,
	 &block_offset,
	 3,
	 extent_data,
	 16 );

	memory_set(
	 kek_data,
	 0,
	 160 );

	kek_data_size = fsapfs_test_encrypted_image_set_kek(
	                 kek_data,
	                 kek_flags,
	                 wrapped_master_key );

	fsapfs_test_encrypted_image_add_entry(
	 block,
	 &block_offset,
	 2,
	 kek_data,
	 kek_data_size );

	fsapfs_test_synthetic_image_set_block_checksum(
	 block );

	/* The volume key bag with the wrapped volume key, encrypted with the volume identifier
	 */
	block = &( image[ 14 * 4096 ] );

	memory_copy(
	 &( block[ 24 ] ),
	 "scer",
	 4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 32 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 34 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 36 ] ),
	 (uint32_t) 256 );

	block_offset = 48;

	memory_set(
	 kek_data,
	 0,
	 160 );

	kek_data_size = fsapfs_test_encrypted_image_set_kek(
	                 kek_data,
	                 kek_flags,
	                 wrapped_volume_key );

	fsapfs_test_encrypted_image_add_entry(
	 block,
	 &block_offset,
	 3,
	 kek_data,
	 kek_data_size );

	if( fsapfs_test_encrypted_image_encrypt(
	     fsapfs_test_encrypted_image_volume_identifier,
	     fsapfs_test_encrypted_image_volume_identifier,
	     block,
	     4096,
	     14 * 8,
	     error ) != 1 )
	{
		return( -1 );
	}
	/* The file system B-tree root node and the data of "hello.txt" and of the extended attribute
	 */
	if( fsapfs_test_encrypted_image_encrypt(
	     key_data,
	     tweak_key,
	     &( image[ 7 * 4096 ] ),
	     4096,
	     7 * 8,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( fsapfs_test_encrypted_image_encrypt(
	     key_data,
	     tweak_key,
	     &( image[ 9 * 4096 ] ),
	     4096,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( fsapfs_test_encrypted_image_encrypt(
	     key_data,
	     tweak_key,
	     &( image[ 13 * 4096 ] ),
	     4096,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Encrypts the container key bag in block 11 with the container identifier
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_encrypted_image_encrypt_container_key_bag(
     uint8_t *image,
     libcerror_error_t **error )
{
	/* The container identifier is stored at offset 72 of the container superblock
	 */
	return( fsapfs_test_encrypted_image_encrypt(
	         &( image[ 72 ] ),
	         &( image[ 72 ] ),
	         &( image[ 11 * 4096 ] ),
	         4096,
	         11 * 8,
	         error ) );
}

#endif /* defined( HAVE_FSAPFS_TEST_ENCRYPTED_IMAGE ) */
