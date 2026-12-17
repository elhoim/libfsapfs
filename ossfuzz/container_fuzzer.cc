/*
 * OSS-Fuzz target for libfsapfs container type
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
#include <stdio.h>
#include <unistd.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libfsapfs.h"

#if !defined( LIBFSAPFS_HAVE_BFIO )

/* Determines if a file contains an APFS container signature using a Basic File IO (bfio) handle
 * Returns 1 if true, 0 if not or -1 on error
 */
LIBFSAPFS_EXTERN \
int libfsapfs_check_container_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libfsapfs_error_t **error );

/* Determines if a file contains an APFS volume signature using a Basic File IO (bfio) handle
 * Returns 1 if true, 0 if not or -1 on error
 */
LIBFSAPFS_EXTERN \
int libfsapfs_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libfsapfs_error_t **error );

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

/* POSIX function that is not exposed in C++ mode
 */
int mkstemp( char *name );

static int libfsapfs_fuzzer_support_tested = 0;
static int libfsapfs_fuzzer_path_tested    = 0;

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t container_identifier[ 16 ];
	char error_string[ 256 ];
	char path_name[ 48 ] = "/tmp/libfsapfs_fuzzer_XXXXXX";

#if defined( LIBFSAPFS_HAVE_WIDE_CHARACTER_TYPE )
	wchar_t path_wide_name[ 48 ];
#endif

	FILE *data_file                       = NULL;
	FILE *notify_stream                   = NULL;
	libbfio_handle_t *file_io_handle      = NULL;
	libfsapfs_container_t *container      = NULL;
	libfsapfs_container_t *path_container = NULL;
	libfsapfs_error_t *error              = NULL;
	size64_t container_size               = 0;
	uint32_t value_32bit                  = 0;
	int codepage                          = 0;
	int fd                                = 0;
	int is_locked                         = 0;
	int number_of_volumes                 = 0;

#if defined( LIBFSAPFS_HAVE_WIDE_CHARACTER_TYPE )
	size_t wide_name_length               = 0;
#endif

	if( libfsapfs_fuzzer_support_tested == 0 )
	{
		libfsapfs_fuzzer_support_tested = 1;

		/* Test the library support, notify and error functions once
		 */
		libfsapfs_get_version();

		value_32bit = (uint32_t) libfsapfs_get_access_flags_read();
		(void) value_32bit;

		libfsapfs_get_codepage(
		 &codepage,
		 NULL );

		libfsapfs_set_codepage(
		 1252,
		 NULL );

		libfsapfs_set_codepage(
		 1234,
		 &error );

		if( error != NULL )
		{
			libfsapfs_error_sprint(
			 error,
			 error_string,
			 sizeof( error_string ) );

			libfsapfs_error_backtrace_sprint(
			 error,
			 error_string,
			 sizeof( error_string ) );

			notify_stream = fopen(
			                 "/dev/null",
			                 "a" );

			if( notify_stream != NULL )
			{
				libfsapfs_error_fprint(
				 error,
				 notify_stream );

				libfsapfs_error_backtrace_fprint(
				 error,
				 notify_stream );

				libfsapfs_notify_set_verbose(
				 0 );

				if( libfsapfs_notify_set_stream(
				     notify_stream,
				     NULL ) == 1 )
				{
					libfsapfs_notify_set_stream(
					 NULL,
					 NULL );
				}
				fclose(
				 notify_stream );

				notify_stream = NULL;
			}
			libfsapfs_error_free(
			 &error );
		}
		libfsapfs_set_codepage(
		 0,
		 NULL );

		if( libfsapfs_notify_stream_open(
		     "/dev/null",
		     NULL ) == 1 )
		{
			libfsapfs_notify_stream_close(
			 NULL );
		}
		libfsapfs_notify_stream_open(
		 NULL,
		 NULL );
	}
	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsapfs_check_container_signature_file_io_handle(
	     file_io_handle,
	     NULL ) == -1 )
	{
		goto on_error_libbfio;
	}
	if( libfsapfs_check_volume_signature_file_io_handle(
	     file_io_handle,
	     NULL ) == -1 )
	{
		goto on_error_libbfio;
	}
	if( libfsapfs_container_initialize(
	     &container,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	/* Test the error branches of the container functions
	 * before the container is opened
	 */
	libfsapfs_container_close(
	 container,
	 NULL );

	libfsapfs_container_signal_abort(
	 container,
	 NULL );

	libfsapfs_container_open(
	 container,
	 NULL,
	 LIBFSAPFS_OPEN_READ,
	 NULL );

#if defined( LIBFSAPFS_HAVE_WIDE_CHARACTER_TYPE )
	libfsapfs_container_open_wide(
	 container,
	 NULL,
	 LIBFSAPFS_OPEN_READ,
	 NULL );
#endif
	if( libfsapfs_container_open_file_io_handle(
	     container,
	     file_io_handle,
	     LIBFSAPFS_OPEN_READ,
	     &error ) != 1 )
	{
		if( error != NULL )
		{
			libfsapfs_error_sprint(
			 error,
			 error_string,
			 sizeof( error_string ) );

			libfsapfs_error_backtrace_sprint(
			 error,
			 error_string,
			 sizeof( error_string ) );

			libfsapfs_error_free(
			 &error );
		}
		goto on_error_libfsapfs;
	}
	if( libfsapfs_container_get_size(
	     container,
	     &container_size,
	     NULL ) != 1 )
	{
		goto on_error_libfsapfs;
	}
	if( libfsapfs_container_get_identifier(
	     container,
	     container_identifier,
	     16,
	     NULL ) != 1 )
	{
		goto on_error_libfsapfs;
	}
	is_locked = libfsapfs_container_is_locked(
	             container,
	             NULL );

	if( is_locked == -1 )
	{
		goto on_error_libfsapfs;
	}
	if( libfsapfs_container_get_number_of_volumes(
	     container,
	     &number_of_volumes,
	     NULL ) != 1 )
	{
		goto on_error_libfsapfs;
	}
	libfsapfs_container_signal_abort(
	 container,
	 NULL );

	libfsapfs_container_close(
	 container,
	 NULL );

	/* Test the filename based functions by writing the input data
	 * to a temporary file for small inputs or once for large inputs
	 */
	if( ( size >= 36 )
	 && ( data[ 32 ] == (uint8_t) 'N' )
	 && ( data[ 33 ] == (uint8_t) 'X' )
	 && ( data[ 34 ] == (uint8_t) 'S' )
	 && ( data[ 35 ] == (uint8_t) 'B' )
	 && ( ( size <= 65536 )
	  ||  ( libfsapfs_fuzzer_path_tested == 0 ) ) )
	{
		libfsapfs_fuzzer_path_tested = 1;

		fd = mkstemp(
		      path_name );

		if( fd != -1 )
		{
			data_file = fopen(
			             path_name,
			             "wb" );

			if( data_file != NULL )
			{
				fwrite(
				 data,
				 1,
				 size,
				 data_file );

				fclose(
				 data_file );

				data_file = NULL;
			}
			close(
			 fd );

			libfsapfs_check_container_signature(
			 path_name,
			 NULL );

			libfsapfs_check_volume_signature(
			 path_name,
			 NULL );

			if( libfsapfs_container_initialize(
			     &path_container,
			     NULL ) == 1 )
			{
				if( libfsapfs_container_open(
				     path_container,
				     path_name,
				     LIBFSAPFS_OPEN_READ,
				     NULL ) == 1 )
				{
					libfsapfs_container_get_size(
					 path_container,
					 &container_size,
					 NULL );

					libfsapfs_container_get_number_of_volumes(
					 path_container,
					 &number_of_volumes,
					 NULL );

					libfsapfs_container_close(
					 path_container,
					 NULL );
				}
				libfsapfs_container_free(
				 &path_container,
				 NULL );
			}
#if defined( LIBFSAPFS_HAVE_WIDE_CHARACTER_TYPE )
			wide_name_length = 0;

			while( ( wide_name_length < 47 )
			    && ( path_name[ wide_name_length ] != 0 ) )
			{
				path_wide_name[ wide_name_length ] = (wchar_t) path_name[ wide_name_length ];

				wide_name_length++;
			}
			path_wide_name[ wide_name_length ] = 0;

			libfsapfs_check_container_signature_wide(
			 path_wide_name,
			 NULL );

			libfsapfs_check_volume_signature_wide(
			 path_wide_name,
			 NULL );

			if( libfsapfs_container_initialize(
			     &path_container,
			     NULL ) == 1 )
			{
				if( libfsapfs_container_open_wide(
				     path_container,
				     path_wide_name,
				     LIBFSAPFS_OPEN_READ,
				     NULL ) == 1 )
				{
					libfsapfs_container_close(
					 path_container,
					 NULL );
				}
				libfsapfs_container_free(
				 &path_container,
				 NULL );
			}
#endif /* defined( LIBFSAPFS_HAVE_WIDE_CHARACTER_TYPE ) */

			unlink(
			 path_name );
		}
	}

on_error_libfsapfs:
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
