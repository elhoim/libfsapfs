/*
 * OSS-Fuzz target for libfsapfs file_entry type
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
#include <stdio.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libfsapfs.h"

#if !defined( LIBFSAPFS_HAVE_BFIO )

/* Opens a container using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBFSAPFS_EXTERN \
int libfsapfs_container_open_file_io_handle(
     libfsapfs_container_t *container,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsapfs_error_t **error );

#endif /* !defined( LIBFSAPFS_HAVE_BFIO ) */

static uint64_t libfsapfs_fuzzer_state = 0;

/* Advances the fuzzer state and returns the next 32-bit value
 */
static uint32_t libfsapfs_fuzzer_next_u32(
                 void )
{
	uint64_t value = libfsapfs_fuzzer_state + 0x9e3779b97f4a7c15ULL;

	value  = ( value ^ byte_stream_bit_rotate_right_64bit( value, 30 ) ) * 0xbf58476d1ce4e5b9ULL;
	value  = ( value ^ byte_stream_bit_rotate_right_64bit( value, 27 ) ) * 0x94d049bb133111ebULL;
	value  = value ^ byte_stream_bit_rotate_right_64bit( value, 31 );
	libfsapfs_fuzzer_state = value;

	return( (uint32_t) value );
}

#define LIBFSAPFS_FUZZER_MAXIMUM_DEPTH				4
#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_ENTRIES		64
#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_EXTENDED_ATTRIBUTES	16
#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_EXTENTS		16
#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_SUB_ENTRIES		32
#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_VOLUMES		16
#define LIBFSAPFS_FUZZER_MAXIMUM_READ_ITERATIONS		16

/* Fuzzes a single file entry and recursively walks sub-file entries
 */
static void libfsapfs_fuzzer_fuzz_file_entry(
             libfsapfs_file_entry_t *file_entry,
             int depth,
             int *remaining_entries,
             uint32_t iteration_limit,
             uint32_t read_whence,
             int reverse_read_pattern )
{
	uint8_t buffer[ 4096 ];
	uint8_t flipped_utf8_name[ 256 ];
	uint8_t utf8_string[ 256 ];
	uint16_t flipped_utf16_name[ 256 ];
	uint16_t utf16_default_name[ 6 ] = { 'a', '_', 'f', 'i', 'l', 'e' };
	uint16_t utf16_string[ 256 ];

	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_extended_attribute_t *lookup_attribute   = NULL;
	libfsapfs_file_entry_t *child_file_entry           = NULL;
	libfsapfs_file_entry_t *lookup_file_entry          = NULL;
	libfsapfs_file_entry_t *parent_file_entry          = NULL;
	ssize_t read_count                                 = 0;
	int64_t posix_time                                 = 0;
	size64_t extent_size                               = 0;
	size64_t file_size                                 = 0;
	size_t character_index                             = 0;
	size_t read_size                                   = 0;
	size_t utf8_string_size                            = 0;
	size_t utf16_string_size                           = 0;
	off64_t extent_offset                              = 0;
	off64_t file_offset                                = 0;
	off64_t seek_target                                = 0;
	uint64_t value_64bit                               = 0;
	uint32_t extent_flags                              = 0;
	uint32_t major_device_number                       = 0;
	uint32_t minor_device_number                       = 0;
	uint32_t value_32bit                               = 0;
	uint16_t value_16bit                               = 0;
	int extended_attribute_index                       = 0;
	int extent_index                                   = 0;
	int number_of_extended_attributes                  = 0;
	int number_of_extents                              = 0;
	int number_of_sub_file_entries                     = 0;
	int read_iterator                                  = 0;
	int result                                         = 0;
	int sub_file_entry_index                           = 0;
	int whence                                         = SEEK_SET;

	if( ( file_entry == NULL )
	 || ( depth > LIBFSAPFS_FUZZER_MAXIMUM_DEPTH )
	 || ( *remaining_entries <= 0 ) )
	{
		return;
	}
	( *remaining_entries )--;

	libfsapfs_file_entry_get_identifier(
	 file_entry,
	 &value_64bit,
	 NULL );

	libfsapfs_file_entry_get_parent_identifier(
	 file_entry,
	 &value_64bit,
	 NULL );

	result = libfsapfs_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_file_entry,
	          NULL );

	if( result == 1 )
	{
		libfsapfs_file_entry_free(
		 &parent_file_entry,
		 NULL );
	}
	libfsapfs_file_entry_get_creation_time(
	 file_entry,
	 &posix_time,
	 NULL );

	libfsapfs_file_entry_get_modification_time(
	 file_entry,
	 &posix_time,
	 NULL );

	libfsapfs_file_entry_get_access_time(
	 file_entry,
	 &posix_time,
	 NULL );

	libfsapfs_file_entry_get_inode_change_time(
	 file_entry,
	 &posix_time,
	 NULL );

	libfsapfs_file_entry_get_added_time(
	 file_entry,
	 &posix_time,
	 NULL );

	libfsapfs_file_entry_get_file_mode(
	 file_entry,
	 &value_16bit,
	 NULL );

	libfsapfs_file_entry_get_number_of_links(
	 file_entry,
	 &value_32bit,
	 NULL );

	libfsapfs_file_entry_get_owner_identifier(
	 file_entry,
	 &value_32bit,
	 NULL );

	libfsapfs_file_entry_get_group_identifier(
	 file_entry,
	 &value_32bit,
	 NULL );

	libfsapfs_file_entry_get_device_identifier(
	 file_entry,
	 &value_32bit,
	 NULL );

	libfsapfs_file_entry_get_device_number(
	 file_entry,
	 &major_device_number,
	 &minor_device_number,
	 NULL );

	if( ( libfsapfs_file_entry_get_utf8_name_size(
	       file_entry,
	       &utf8_string_size,
	       NULL ) == 1 )
	 && ( utf8_string_size > 0 ) )
	{
		libfsapfs_file_entry_get_utf8_name(
		 file_entry,
		 utf8_string,
		 sizeof( utf8_string ),
		 NULL );
	}
	if( ( libfsapfs_file_entry_get_utf16_name_size(
	       file_entry,
	       &utf16_string_size,
	       NULL ) == 1 )
	 && ( utf16_string_size > 0 ) )
	{
		libfsapfs_file_entry_get_utf16_name(
		 file_entry,
		 utf16_string,
		 sizeof( utf16_string ) / sizeof( uint16_t ),
		 NULL );
	}
	if( ( libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
	       file_entry,
	       &utf8_string_size,
	       NULL ) == 1 )
	 && ( utf8_string_size > 0 ) )
	{
		libfsapfs_file_entry_get_utf8_symbolic_link_target(
		 file_entry,
		 utf8_string,
		 sizeof( utf8_string ),
		 NULL );
	}
	if( ( libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
	       file_entry,
	       &utf16_string_size,
	       NULL ) == 1 )
	 && ( utf16_string_size > 0 ) )
	{
		libfsapfs_file_entry_get_utf16_symbolic_link_target(
		 file_entry,
		 utf16_string,
		 sizeof( utf16_string ) / sizeof( uint16_t ),
		 NULL );
	}
	libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	 file_entry,
	 (uint8_t *) "a_file",
	 6,
	 NULL );

	libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	 file_entry,
	 utf16_default_name,
	 6,
	 NULL );

	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "a_file",
	          6,
	          &lookup_attribute,
	          NULL );

	if( result == 1 )
	{
		libfsapfs_extended_attribute_free(
		 &lookup_attribute,
		 NULL );
	}
	result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_default_name,
	          6,
	          &lookup_attribute,
	          NULL );

	if( result == 1 )
	{
		libfsapfs_extended_attribute_free(
		 &lookup_attribute,
		 NULL );
	}
	if( libfsapfs_file_entry_get_number_of_extended_attributes(
	     file_entry,
	     &number_of_extended_attributes,
	     NULL ) == 1 )
	{
		for( extended_attribute_index = 0;
		     ( extended_attribute_index < number_of_extended_attributes )
		  && ( extended_attribute_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_EXTENDED_ATTRIBUTES );
		     extended_attribute_index++ )
		{
			if( libfsapfs_file_entry_get_extended_attribute_by_index(
			     file_entry,
			     extended_attribute_index,
			     &extended_attribute,
			     NULL ) != 1 )
			{
				continue;
			}
			if( ( libfsapfs_extended_attribute_get_utf8_name_size(
			       extended_attribute,
			       &utf8_string_size,
			       NULL ) == 1 )
			 && ( utf8_string_size > 1 )
			 && ( utf8_string_size <= sizeof( utf8_string ) ) )
			{
				if( libfsapfs_extended_attribute_get_utf8_name(
				     extended_attribute,
				     utf8_string,
				     sizeof( utf8_string ),
				     NULL ) == 1 )
				{
					libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
					 file_entry,
					 utf8_string,
					 utf8_string_size - 1,
					 NULL );

					result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
					          file_entry,
					          utf8_string,
					          utf8_string_size - 1,
					          &lookup_attribute,
					          NULL );

					if( result == 1 )
					{
						libfsapfs_extended_attribute_free(
						 &lookup_attribute,
						 NULL );
					}
				}
			}
			if( ( libfsapfs_extended_attribute_get_utf16_name_size(
			       extended_attribute,
			       &utf16_string_size,
			       NULL ) == 1 )
			 && ( utf16_string_size > 1 )
			 && ( utf16_string_size <= ( sizeof( utf16_string ) / sizeof( uint16_t ) ) ) )
			{
				if( libfsapfs_extended_attribute_get_utf16_name(
				     extended_attribute,
				     utf16_string,
				     sizeof( utf16_string ) / sizeof( uint16_t ),
				     NULL ) == 1 )
				{
					libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
					 file_entry,
					 utf16_string,
					 utf16_string_size - 1,
					 NULL );

					result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name(
					          file_entry,
					          utf16_string,
					          utf16_string_size - 1,
					          &lookup_attribute,
					          NULL );

					if( result == 1 )
					{
						libfsapfs_extended_attribute_free(
						 &lookup_attribute,
						 NULL );
					}
				}
			}
			libfsapfs_extended_attribute_free(
			 &extended_attribute,
			 NULL );
		}
	}
	libfsapfs_file_entry_get_offset(
	 file_entry,
	 &file_offset,
	 NULL );

	if( ( libfsapfs_file_entry_get_size(
	       file_entry,
	       &file_size,
	       NULL ) == 1 )
	 && ( file_size > 0 )
	 && ( file_size <= (size64_t) INT64_MAX ) )
	{
		if( read_whence == 0 )
		{
			whence = SEEK_SET;
		}
		else if( read_whence == 1 )
		{
			whence = SEEK_CUR;
		}
		else
		{
			whence = SEEK_END;
		}
		/* Read from the start to exercise compressed and extent-backed streams
		 */
		libfsapfs_file_entry_read_buffer_at_offset(
		 file_entry,
		 buffer,
		 sizeof( buffer ),
		 0,
		 NULL );

		if( reverse_read_pattern != 0 )
		{
			file_offset = (off64_t) file_size - ( (off64_t) file_size % 64 );

			for( read_iterator = 0;
			     ( read_iterator < (int) iteration_limit )
			  && ( file_offset > 0 );
			     read_iterator++ )
			{
				seek_target = ( file_offset > 64 ) ? ( file_offset - 64 ) : 0;

				if( libfsapfs_file_entry_seek_offset(
				     file_entry,
				     seek_target,
				     SEEK_SET,
				     NULL ) == -1 )
				{
					break;
				}
				read_count = libfsapfs_file_entry_read_buffer(
				              file_entry,
				              buffer,
				              64,
				              NULL );

				if( read_count == -1 )
				{
					break;
				}
				file_offset = ( file_offset > 4096 ) ? ( file_offset - 4096 ) : 0;
			}
		}
		else
		{
			file_offset = 0;

			for( read_iterator = 0;
			     ( read_iterator < (int) iteration_limit )
			  && ( file_offset < (off64_t) file_size );
			     read_iterator++ )
			{
				read_size = (size_t) ( ( read_iterator % 7 ) + 1 ) * 512;

				if( ( read_iterator % 2 ) == 0 )
				{
					read_count = libfsapfs_file_entry_read_buffer_at_offset(
					              file_entry,
					              buffer,
					              read_size,
					              file_offset,
					              NULL );

					if( read_count == -1 )
					{
						break;
					}
					file_offset += 4096;
				}
				else
				{
					seek_target = ( whence == SEEK_END ) ? ( -(off64_t) ( ( read_iterator % 5 ) + 1 ) ) : (off64_t) ( read_iterator % 5 );

					if( libfsapfs_file_entry_seek_offset(
					     file_entry,
					     seek_target,
					     whence,
					     NULL ) == -1 )
					{
						break;
					}
					read_count = libfsapfs_file_entry_read_buffer(
					              file_entry,
					              buffer,
					              read_size,
					              NULL );

					if( read_count == -1 )
					{
						break;
					}
				}
			}
		}
	}
	if( libfsapfs_file_entry_get_number_of_extents(
	     file_entry,
	     &number_of_extents,
	     NULL ) == 1 )
	{
		for( extent_index = 0;
		     ( extent_index < number_of_extents )
		  && ( extent_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_EXTENTS );
		     extent_index++ )
		{
			if( libfsapfs_file_entry_get_extent_by_index(
			     file_entry,
			     extent_index,
			     &extent_offset,
			     &extent_size,
			     &extent_flags,
			     NULL ) != 1 )
			{
				break;
			}
		}
	}
	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (uint8_t *) "a_file",
	          6,
	          &lookup_file_entry,
	          NULL );

	if( result == 1 )
	{
		libfsapfs_file_entry_free(
		 &lookup_file_entry,
		 NULL );
	}
	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_default_name,
	          6,
	          &lookup_file_entry,
	          NULL );

	if( result == 1 )
	{
		libfsapfs_file_entry_free(
		 &lookup_file_entry,
		 NULL );
	}
	if( libfsapfs_file_entry_get_number_of_sub_file_entries(
	     file_entry,
	     &number_of_sub_file_entries,
	     NULL ) == 1 )
	{
		for( sub_file_entry_index = 0;
		     ( sub_file_entry_index < number_of_sub_file_entries )
		  && ( sub_file_entry_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_SUB_ENTRIES )
		  && ( *remaining_entries > 0 );
		     sub_file_entry_index++ )
		{
			if( libfsapfs_file_entry_get_sub_file_entry_by_index(
			     file_entry,
			     sub_file_entry_index,
			     &child_file_entry,
			     NULL ) != 1 )
			{
				continue;
			}
			if( ( libfsapfs_file_entry_get_utf8_name_size(
			       child_file_entry,
			       &utf8_string_size,
			       NULL ) == 1 )
			 && ( utf8_string_size > 1 )
			 && ( utf8_string_size <= sizeof( utf8_string ) ) )
			{
				if( libfsapfs_file_entry_get_utf8_name(
				     child_file_entry,
				     utf8_string,
				     sizeof( utf8_string ),
				     NULL ) == 1 )
				{
					result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
					          file_entry,
					          utf8_string,
					          utf8_string_size - 1,
					          &lookup_file_entry,
					          NULL );

					if( result == 1 )
					{
						libfsapfs_file_entry_free(
						 &lookup_file_entry,
						 NULL );
					}
					for( character_index = 0;
					     character_index < ( utf8_string_size - 1 );
					     character_index++ )
					{
						if( ( utf8_string[ character_index ] >= (uint8_t) 'a' )
						 && ( utf8_string[ character_index ] <= (uint8_t) 'z' ) )
						{
							flipped_utf8_name[ character_index ] = (uint8_t) ( utf8_string[ character_index ] - 32 );
						}
						else if( ( utf8_string[ character_index ] >= (uint8_t) 'A' )
						      && ( utf8_string[ character_index ] <= (uint8_t) 'Z' ) )
						{
							flipped_utf8_name[ character_index ] = (uint8_t) ( utf8_string[ character_index ] + 32 );
						}
						else
						{
							flipped_utf8_name[ character_index ] = utf8_string[ character_index ];
						}
					}
					flipped_utf8_name[ utf8_string_size - 1 ] = 0;

					result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
					          file_entry,
					          flipped_utf8_name,
					          utf8_string_size - 1,
					          &lookup_file_entry,
					          NULL );

					if( result == 1 )
					{
						libfsapfs_file_entry_free(
						 &lookup_file_entry,
						 NULL );
					}
				}
			}
			if( ( libfsapfs_file_entry_get_utf16_name_size(
			       child_file_entry,
			       &utf16_string_size,
			       NULL ) == 1 )
			 && ( utf16_string_size > 1 )
			 && ( utf16_string_size <= ( sizeof( utf16_string ) / sizeof( uint16_t ) ) ) )
			{
				if( libfsapfs_file_entry_get_utf16_name(
				     child_file_entry,
				     utf16_string,
				     sizeof( utf16_string ) / sizeof( uint16_t ),
				     NULL ) == 1 )
				{
					result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
					          file_entry,
					          utf16_string,
					          utf16_string_size - 1,
					          &lookup_file_entry,
					          NULL );

					if( result == 1 )
					{
						libfsapfs_file_entry_free(
						 &lookup_file_entry,
						 NULL );
					}
					for( character_index = 0;
					     character_index < ( utf16_string_size - 1 );
					     character_index++ )
					{
						if( ( utf16_string[ character_index ] >= (uint16_t) 'a' )
						 && ( utf16_string[ character_index ] <= (uint16_t) 'z' ) )
						{
							flipped_utf16_name[ character_index ] = (uint16_t) ( utf16_string[ character_index ] - 32 );
						}
						else if( ( utf16_string[ character_index ] >= (uint16_t) 'A' )
						      && ( utf16_string[ character_index ] <= (uint16_t) 'Z' ) )
						{
							flipped_utf16_name[ character_index ] = (uint16_t) ( utf16_string[ character_index ] + 32 );
						}
						else
						{
							flipped_utf16_name[ character_index ] = utf16_string[ character_index ];
						}
					}
					flipped_utf16_name[ utf16_string_size - 1 ] = 0;

					result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
					          file_entry,
					          flipped_utf16_name,
					          utf16_string_size - 1,
					          &lookup_file_entry,
					          NULL );

					if( result == 1 )
					{
						libfsapfs_file_entry_free(
						 &lookup_file_entry,
						 NULL );
					}
				}
			}
			libfsapfs_fuzzer_fuzz_file_entry(
			 child_file_entry,
			 depth + 1,
			 remaining_entries,
			 iteration_limit,
			 read_whence,
			 reverse_read_pattern );

			libfsapfs_file_entry_free(
			 &child_file_entry,
			 NULL );
		}
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libfsapfs_container_t *container       = NULL;
	libfsapfs_file_entry_t *root_directory = NULL;
	libfsapfs_volume_t *volume             = NULL;
	size_t data_iterator                   = 0;
	size_t hash_size                       = 0;
	uint32_t iteration_limit               = 0;
	uint32_t read_whence                   = 0;
	int is_locked                          = 0;
	int number_of_volumes                  = 0;
	int remaining_entries                  = 0;
	int result                             = 0;
	int reverse_read_pattern               = 0;
	int volume_index                       = 0;

	if( size == 0 )
	{
		return( 0 );
	}
	/* Derives a deterministic set of fuzzing parameters from the input
	 * Hashing at most 4096 bytes avoids scanning multi-megabyte inputs per run
	 */
	libfsapfs_fuzzer_state = 0xcbf29ce484222325ULL ^ (uint64_t) size;
	hash_size              = ( size < 4096 ) ? size : 4096;

	for( data_iterator = 0;
	     data_iterator < hash_size;
	     data_iterator++ )
	{
		libfsapfs_fuzzer_state ^= (uint64_t) data[ data_iterator ];
		libfsapfs_fuzzer_state *= 0x100000001b3ULL;
	}
	iteration_limit      = 1 + ( libfsapfs_fuzzer_next_u32() % LIBFSAPFS_FUZZER_MAXIMUM_READ_ITERATIONS );
	read_whence          = libfsapfs_fuzzer_next_u32() % 3;
	reverse_read_pattern = libfsapfs_fuzzer_next_u32() & 1;

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsapfs_container_initialize(
	     &container,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsapfs_container_open_file_io_handle(
	     container,
	     file_io_handle,
	     LIBFSAPFS_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libfsapfs_container;
	}
	if( libfsapfs_container_get_number_of_volumes(
	     container,
	     &number_of_volumes,
	     NULL ) != 1 )
	{
		goto on_error_libfsapfs_container;
	}
	remaining_entries = LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_ENTRIES;

	for( volume_index = 0;
	     ( volume_index < number_of_volumes )
	  && ( volume_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_VOLUMES )
	  && ( remaining_entries > 0 );
	     volume_index++ )
	{
		result = libfsapfs_container_get_volume_by_index(
		          container,
		          volume_index,
		          &volume,
		          NULL );

		if( result == -1 )
		{
			break;
		}
		if( result == 1 )
		{
			is_locked = libfsapfs_volume_is_locked(
			             volume,
			             NULL );

			if( is_locked == 1 )
			{
				libfsapfs_volume_set_utf8_password(
				 volume,
				 (uint8_t *) "apfs-TEST",
				 9,
				 NULL );

				libfsapfs_volume_unlock(
				 volume,
				 NULL );
			}
			result = libfsapfs_volume_get_root_directory(
			          volume,
			          &root_directory,
			          NULL );

			if( result == 1 )
			{
				libfsapfs_fuzzer_fuzz_file_entry(
				 root_directory,
				 0,
				 &remaining_entries,
				 iteration_limit,
				 read_whence,
				 reverse_read_pattern );

				libfsapfs_file_entry_free(
				 &root_directory,
				 NULL );
			}
		}
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	libfsapfs_container_close(
	 container,
	 NULL );

on_error_libfsapfs_container:
	libfsapfs_container_free(
	 &container,
	 NULL );

on_error_libbfio:
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	return( 0 );
}

} /* extern "C" */
