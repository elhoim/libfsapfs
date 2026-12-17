/*
 * OSS-Fuzz target for libfsapfs volume type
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

#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_VOLUMES		16
#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_SUB_ENTRIES		16
#define LIBFSAPFS_FUZZER_MAXIMUM_PATH_LOOKUPS			32

/* Looks up a path in a volume using both UTF-8 and UTF-16 APIs
 */
static void libfsapfs_fuzzer_lookup_volume_path(
             libfsapfs_volume_t *volume,
             const uint8_t *utf8_path,
             size_t utf8_path_length,
             const uint16_t *utf16_path,
             size_t utf16_path_length )
{
	uint8_t flipped_utf8_path[ 512 ];
	uint16_t flipped_utf16_path[ 512 ];

	libfsapfs_file_entry_t *file_entry = NULL;
	size_t character_index             = 0;
	int result                         = 0;

	if( ( utf8_path != NULL )
	 && ( utf8_path_length > 0 ) )
	{
		result = libfsapfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          utf8_path,
		          utf8_path_length,
		          &file_entry,
		          NULL );

		if( result == 1 )
		{
			libfsapfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
		if( utf8_path_length < sizeof( flipped_utf8_path ) )
		{
			for( character_index = 0;
			     character_index < utf8_path_length;
			     character_index++ )
			{
				if( ( utf8_path[ character_index ] >= (uint8_t) 'a' )
				 && ( utf8_path[ character_index ] <= (uint8_t) 'z' ) )
				{
					flipped_utf8_path[ character_index ] = (uint8_t) ( utf8_path[ character_index ] - 32 );
				}
				else if( ( utf8_path[ character_index ] >= (uint8_t) 'A' )
				      && ( utf8_path[ character_index ] <= (uint8_t) 'Z' ) )
				{
					flipped_utf8_path[ character_index ] = (uint8_t) ( utf8_path[ character_index ] + 32 );
				}
				else
				{
					flipped_utf8_path[ character_index ] = utf8_path[ character_index ];
				}
			}
			flipped_utf8_path[ utf8_path_length ] = 0;

			result = libfsapfs_volume_get_file_entry_by_utf8_path(
			          volume,
			          flipped_utf8_path,
			          utf8_path_length,
			          &file_entry,
			          NULL );

			if( result == 1 )
			{
				libfsapfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
	}
	if( ( utf16_path != NULL )
	 && ( utf16_path_length > 0 ) )
	{
		result = libfsapfs_volume_get_file_entry_by_utf16_path(
		          volume,
		          utf16_path,
		          utf16_path_length,
		          &file_entry,
		          NULL );

		if( result == 1 )
		{
			libfsapfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
		if( utf16_path_length < ( sizeof( flipped_utf16_path ) / sizeof( uint16_t ) ) )
		{
			for( character_index = 0;
			     character_index < utf16_path_length;
			     character_index++ )
			{
				if( ( utf16_path[ character_index ] >= (uint16_t) 'a' )
				 && ( utf16_path[ character_index ] <= (uint16_t) 'z' ) )
				{
					flipped_utf16_path[ character_index ] = (uint16_t) ( utf16_path[ character_index ] - 32 );
				}
				else if( ( utf16_path[ character_index ] >= (uint16_t) 'A' )
				      && ( utf16_path[ character_index ] <= (uint16_t) 'Z' ) )
				{
					flipped_utf16_path[ character_index ] = (uint16_t) ( utf16_path[ character_index ] + 32 );
				}
				else
				{
					flipped_utf16_path[ character_index ] = utf16_path[ character_index ];
				}
			}
			flipped_utf16_path[ utf16_path_length ] = 0;

			result = libfsapfs_volume_get_file_entry_by_utf16_path(
			          volume,
			          flipped_utf16_path,
			          utf16_path_length,
			          &file_entry,
			          NULL );

			if( result == 1 )
			{
				libfsapfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
	}
}

/* Walks a directory and tests volume-level identifier and path lookups
 */
static void libfsapfs_fuzzer_walk_volume_paths(
             libfsapfs_volume_t *volume,
             libfsapfs_file_entry_t *directory,
             const uint8_t *utf8_prefix,
             size_t utf8_prefix_length,
             const uint16_t *utf16_prefix,
             size_t utf16_prefix_length,
             int depth,
             int *remaining_lookups )
{
	uint8_t child_utf8_name[ 256 ];
	uint8_t child_utf8_path[ 512 ];
	uint16_t child_utf16_name[ 256 ];
	uint16_t child_utf16_path[ 512 ];

	libfsapfs_file_entry_t *lookup_entry = NULL;
	libfsapfs_file_entry_t *sub_entry    = NULL;
	size_t character_index               = 0;
	size_t utf8_name_length              = 0;
	size_t utf8_name_size                = 0;
	size_t utf8_path_length              = 0;
	size_t utf16_name_length             = 0;
	size_t utf16_name_size               = 0;
	size_t utf16_path_length             = 0;
	uint64_t identifier                  = 0;
	int number_of_sub_file_entries       = 0;
	int result                           = 0;
	int sub_entry_index                  = 0;

	if( ( depth > 2 )
	 || ( *remaining_lookups <= 0 ) )
	{
		return;
	}
	if( libfsapfs_file_entry_get_number_of_sub_file_entries(
	     directory,
	     &number_of_sub_file_entries,
	     NULL ) != 1 )
	{
		return;
	}
	for( sub_entry_index = 0;
	     ( sub_entry_index < number_of_sub_file_entries )
	  && ( sub_entry_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_SUB_ENTRIES )
	  && ( *remaining_lookups > 0 );
	     sub_entry_index++ )
	{
		if( libfsapfs_file_entry_get_sub_file_entry_by_index(
		     directory,
		     sub_entry_index,
		     &sub_entry,
		     NULL ) != 1 )
		{
			continue;
		}
		( *remaining_lookups )--;

		if( libfsapfs_file_entry_get_identifier(
		     sub_entry,
		     &identifier,
		     NULL ) == 1 )
		{
			result = libfsapfs_volume_get_file_entry_by_identifier(
			          volume,
			          identifier,
			          &lookup_entry,
			          NULL );

			if( result == 1 )
			{
				libfsapfs_file_entry_free(
				 &lookup_entry,
				 NULL );
			}
		}
		utf8_path_length  = 0;
		utf16_path_length = 0;

		if( ( libfsapfs_file_entry_get_utf8_name_size(
		       sub_entry,
		       &utf8_name_size,
		       NULL ) == 1 )
		 && ( utf8_name_size > 1 )
		 && ( utf8_name_size <= sizeof( child_utf8_name ) ) )
		{
			if( libfsapfs_file_entry_get_utf8_name(
			     sub_entry,
			     child_utf8_name,
			     sizeof( child_utf8_name ),
			     NULL ) == 1 )
			{
				utf8_name_length = utf8_name_size - 1;

				if( ( utf8_prefix_length + 1 + utf8_name_length ) < sizeof( child_utf8_path ) )
				{
					for( character_index = 0;
					     character_index < utf8_prefix_length;
					     character_index++ )
					{
						child_utf8_path[ character_index ] = utf8_prefix[ character_index ];
					}
					child_utf8_path[ utf8_prefix_length ] = (uint8_t) '/';

					for( character_index = 0;
					     character_index < utf8_name_length;
					     character_index++ )
					{
						child_utf8_path[ utf8_prefix_length + 1 + character_index ] = child_utf8_name[ character_index ];
					}
					utf8_path_length                    = utf8_prefix_length + 1 + utf8_name_length;
					child_utf8_path[ utf8_path_length ] = 0;
				}
			}
		}
		if( ( libfsapfs_file_entry_get_utf16_name_size(
		       sub_entry,
		       &utf16_name_size,
		       NULL ) == 1 )
		 && ( utf16_name_size > 1 )
		 && ( utf16_name_size <= ( sizeof( child_utf16_name ) / sizeof( uint16_t ) ) ) )
		{
			if( libfsapfs_file_entry_get_utf16_name(
			     sub_entry,
			     child_utf16_name,
			     sizeof( child_utf16_name ) / sizeof( uint16_t ),
			     NULL ) == 1 )
			{
				utf16_name_length = utf16_name_size - 1;

				if( ( utf16_prefix_length + 1 + utf16_name_length ) < ( sizeof( child_utf16_path ) / sizeof( uint16_t ) ) )
				{
					for( character_index = 0;
					     character_index < utf16_prefix_length;
					     character_index++ )
					{
						child_utf16_path[ character_index ] = utf16_prefix[ character_index ];
					}
					child_utf16_path[ utf16_prefix_length ] = (uint16_t) '/';

					for( character_index = 0;
					     character_index < utf16_name_length;
					     character_index++ )
					{
						child_utf16_path[ utf16_prefix_length + 1 + character_index ] = child_utf16_name[ character_index ];
					}
					utf16_path_length                     = utf16_prefix_length + 1 + utf16_name_length;
					child_utf16_path[ utf16_path_length ] = 0;
				}
			}
		}
		libfsapfs_fuzzer_lookup_volume_path(
		 volume,
		 child_utf8_path,
		 utf8_path_length,
		 child_utf16_path,
		 utf16_path_length );

		if( ( depth < 2 )
		 && ( utf8_path_length > 0 ) )
		{
			libfsapfs_fuzzer_walk_volume_paths(
			 volume,
			 sub_entry,
			 child_utf8_path,
			 utf8_path_length,
			 child_utf16_path,
			 utf16_path_length,
			 depth + 1,
			 remaining_lookups );
		}
		libfsapfs_file_entry_free(
		 &sub_entry,
		 NULL );
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t utf8_password[ 17 ];
	uint8_t utf8_string[ 256 ];
	uint8_t volume_identifier[ 16 ];
	uint16_t utf16_password[ 16 ];
	uint16_t utf16_path[ 1 ]              = { 0x002f };
	uint16_t utf16_recovery_password[ 16 ];
	uint16_t utf16_string[ 256 ];
	uint16_t utf16_test_password[ 9 ]     = { 'a', 'p', 'f', 's', '-', 'T', 'E', 'S', 'T' };

	libbfio_handle_t *file_io_handle             = NULL;
	libfsapfs_container_t *container             = NULL;
	libfsapfs_file_entry_t *file_entry           = NULL;
	libfsapfs_file_entry_t *root_directory       = NULL;
	libfsapfs_snapshot_t *snapshot               = NULL;
	libfsapfs_volume_t *volume                   = NULL;
	size64_t volume_size                         = 0;
	size_t data_iterator                         = 0;
	size_t hash_size                             = 0;
	size_t password_data_offset                  = 0;
	size_t password_size                         = 0;
	size_t utf8_string_size                      = 0;
	size_t utf16_string_size                     = 0;
	uint64_t compatible_features_flags           = 0;
	uint64_t incompatible_features_flags         = 0;
	uint64_t next_file_entry_identifier          = 0;
	uint64_t read_only_compatible_features_flags = 0;
	uint32_t unlock_mode                         = 0;
	int is_locked                                = 0;
	int number_of_snapshots                      = 0;
	int number_of_volumes                        = 0;
	int password_iterator                        = 0;
	int remaining_lookups                        = 0;
	int result                                   = 0;
	int volume_index                             = 0;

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
	for( volume_index = 0;
	     ( volume_index < number_of_volumes )
	  && ( volume_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_VOLUMES );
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
			libfsapfs_volume_get_features_flags(
			 volume,
			 &compatible_features_flags,
			 &incompatible_features_flags,
			 &read_only_compatible_features_flags,
			 NULL );

			libfsapfs_volume_get_size(
			 volume,
			 &volume_size,
			 NULL );

			libfsapfs_volume_get_identifier(
			 volume,
			 volume_identifier,
			 16,
			 NULL );

			if( ( libfsapfs_volume_get_utf8_name_size(
			       volume,
			       &utf8_string_size,
			       NULL ) == 1 )
			 && ( utf8_string_size > 0 ) )
			{
				libfsapfs_volume_get_utf8_name(
				 volume,
				 utf8_string,
				 sizeof( utf8_string ),
				 NULL );
			}
			if( ( libfsapfs_volume_get_utf16_name_size(
			       volume,
			       &utf16_string_size,
			       NULL ) == 1 )
			 && ( utf16_string_size > 0 ) )
			{
				libfsapfs_volume_get_utf16_name(
				 volume,
				 utf16_string,
				 sizeof( utf16_string ) / sizeof( uint16_t ),
				 NULL );
			}
			is_locked = libfsapfs_volume_is_locked(
			             volume,
			             NULL );

			if( is_locked == 1 )
			{
				password_size        = 1 + ( libfsapfs_fuzzer_next_u32() % 16 );
				password_data_offset = (size_t) ( libfsapfs_fuzzer_next_u32() % size );

				if( ( password_data_offset + password_size ) > size )
				{
					password_size = size - password_data_offset;
				}
				for( password_iterator = 0;
				     (size_t) password_iterator < password_size;
				     password_iterator++ )
				{
					utf8_password[ password_iterator ]  = data[ password_data_offset + (size_t) password_iterator ];
					utf16_password[ password_iterator ] = (uint16_t) ( libfsapfs_fuzzer_next_u32() & 0xff );

					if( utf16_password[ password_iterator ] == 0 )
					{
						utf16_password[ password_iterator ] = 'a';
					}
					utf16_recovery_password[ password_iterator ] = (uint16_t) ( 'A' + ( libfsapfs_fuzzer_next_u32() % 26 ) );
				}
				utf8_password[ password_size ] = 0;

				libfsapfs_volume_set_utf8_password(
				 volume,
				 utf8_password,
				 password_size,
				 NULL );

				libfsapfs_volume_set_utf16_password(
				 volume,
				 utf16_password,
				 password_size,
				 NULL );

				libfsapfs_volume_set_utf8_recovery_password(
				 volume,
				 utf8_password,
				 password_size,
				 NULL );

				libfsapfs_volume_set_utf16_recovery_password(
				 volume,
				 utf16_recovery_password,
				 password_size,
				 NULL );

				unlock_mode = libfsapfs_fuzzer_next_u32() & 1;

				if( unlock_mode == 0 )
				{
					libfsapfs_volume_set_utf8_password(
					 volume,
					 (uint8_t *) "apfs-TEST",
					 9,
					 NULL );
				}
				else
				{
					libfsapfs_volume_set_utf16_password(
					 volume,
					 utf16_test_password,
					 9,
					 NULL );
				}
				libfsapfs_volume_unlock(
				 volume,
				 NULL );
			}
			libfsapfs_volume_get_next_file_entry_identifier(
			 volume,
			 &next_file_entry_identifier,
			 NULL );

			result = libfsapfs_volume_get_file_entry_by_identifier(
			          volume,
			          1,
			          &file_entry,
			          NULL );

			if( result == 1 )
			{
				libfsapfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			result = libfsapfs_volume_get_file_entry_by_utf8_path(
			          volume,
			          (uint8_t *) "/",
			          1,
			          &file_entry,
			          NULL );

			if( result == 1 )
			{
				libfsapfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			result = libfsapfs_volume_get_file_entry_by_utf16_path(
			          volume,
			          utf16_path,
			          1,
			          &file_entry,
			          NULL );

			if( result == 1 )
			{
				libfsapfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			result = libfsapfs_volume_get_root_directory(
			          volume,
			          &root_directory,
			          NULL );

			if( result == 1 )
			{
				remaining_lookups = LIBFSAPFS_FUZZER_MAXIMUM_PATH_LOOKUPS;

				libfsapfs_fuzzer_walk_volume_paths(
				 volume,
				 root_directory,
				 (uint8_t *) "",
				 0,
				 utf16_path,
				 0,
				 1,
				 &remaining_lookups );

				libfsapfs_file_entry_free(
				 &root_directory,
				 NULL );
			}
			if( libfsapfs_volume_get_number_of_snapshots(
			     volume,
			     &number_of_snapshots,
			     NULL ) == 1 )
			{
				if( number_of_snapshots > 0 )
				{
					result = libfsapfs_volume_get_snapshot_by_index(
					          volume,
					          0,
					          &snapshot,
					          NULL );

					if( result == 1 )
					{
						libfsapfs_snapshot_free(
						 &snapshot,
						 NULL );
					}
				}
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
