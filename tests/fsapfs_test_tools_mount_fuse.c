/*
 * Tools mount_fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_rwlock.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#include "../fsapfstools/mount_fuse.h"
#include "../fsapfstools/mount_handle.h"

/* The names of the members of mount_fuse_stat_t
 */
#if defined( __APPLE__ ) && defined( FUSE_DARWIN_ENABLE_EXTENSIONS ) && FUSE_DARWIN_ENABLE_EXTENSIONS == 1
#define FSAPFS_TEST_STAT_SIZE	size
#define FSAPFS_TEST_STAT_MODE	mode
#define FSAPFS_TEST_STAT_NLINK	nlink
#define FSAPFS_TEST_STAT_ATIME	atimespec.tv_sec
#define FSAPFS_TEST_STAT_CTIME	ctimespec.tv_sec
#define FSAPFS_TEST_STAT_MTIME	mtimespec.tv_sec
#else
#define FSAPFS_TEST_STAT_SIZE	st_size
#define FSAPFS_TEST_STAT_MODE	st_mode
#define FSAPFS_TEST_STAT_NLINK	st_nlink
#define FSAPFS_TEST_STAT_ATIME	st_atime
#define FSAPFS_TEST_STAT_CTIME	st_ctime
#define FSAPFS_TEST_STAT_MTIME	st_mtime
#endif

/* The mount handle used by the fuse functions, normally provided by fsapfsmount
 */
mount_handle_t *fsapfsmount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

/* ENODATA is not available on BSD, where mount_fuse.c uses ENOATTR instead
 */
#if !defined( ENODATA )
#define ENODATA ENOATTR
#endif

#define FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME	"fsapfs_test_tools_mount_fuse.tmp"

/* The directory entries passed to the filler function
 */
typedef struct fsapfs_test_tools_mount_fuse_entries fsapfs_test_tools_mount_fuse_entries_t;

struct fsapfs_test_tools_mount_fuse_entries
{
	/* The number of entries
	 */
	int number_of_entries;

	/* The number of the entry for which the filler function fails, -1 for none
	 */
	int fail_entry_index;

	/* The names
	 */
	char names[ 16 ][ 32 ];

	/* The file modes
	 */
	uint16_t file_modes[ 16 ];
};

/* Fills a directory entry
 * Returns 0 if successful or 1 if the buffer is full
 */
#if defined( HAVE_LIBFUSE3 )
static int fsapfs_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset FSAPFS_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags FSAPFS_TEST_ATTRIBUTE_UNUSED )
#else
static int fsapfs_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset FSAPFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	fsapfs_test_tools_mount_fuse_entries_t *entries = NULL;
	size_t name_length                              = 0;

	FSAPFS_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	FSAPFS_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	entries = (fsapfs_test_tools_mount_fuse_entries_t *) buffer;

	if( ( entries->number_of_entries >= 16 )
	 || ( entries->number_of_entries == entries->fail_entry_index ) )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length >= 32 )
	{
		return( 1 );
	}
	narrow_string_copy(
	 entries->names[ entries->number_of_entries ],
	 name,
	 name_length + 1 );

	entries->file_modes[ entries->number_of_entries ] = (uint16_t) stat_info->FSAPFS_TEST_STAT_MODE;

	entries->number_of_entries += 1;

	return( 0 );
}

/* Runs the mount_fuse_getattr function
 * Returns the result of the function
 */
static int fsapfs_test_tools_mount_fuse_getattr(
            const char *path,
            mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Runs the mount_fuse_readdir function with the filler function of the tests
 * Returns the result of the function
 */
static int fsapfs_test_tools_mount_fuse_readdir(
            const char *path,
            fsapfs_test_tools_mount_fuse_entries_t *entries,
            struct fuse_file_info *file_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         entries,
	         &fsapfs_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         entries,
	         &fsapfs_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_mount_fuse_set_stat_info(
     void )
{
	fsapfs_test_tools_mount_fuse_entries_t entries;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	memory_set(
	 &entries,
	 0,
	 sizeof( fsapfs_test_tools_mount_fuse_entries_t ) );

	entries.fail_entry_index = -1;

	/* Test regular cases
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x41ed,
	          1000000001,
	          2000000002,
	          3000000003,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "st_size",
	 (uint64_t) stat_info.FSAPFS_TEST_STAT_SIZE,
	 (uint64_t) 1234 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "st_mode",
	 (uint32_t) stat_info.FSAPFS_TEST_STAT_MODE,
	 (uint32_t) 0x41ed );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_nlink",
	 (int) stat_info.FSAPFS_TEST_STAT_NLINK,
	 2 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_atime",
	 (int) stat_info.FSAPFS_TEST_STAT_ATIME,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_ctime",
	 (int) stat_info.FSAPFS_TEST_STAT_CTIME,
	 2 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_mtime",
	 (int) stat_info.FSAPFS_TEST_STAT_MTIME,
	 3 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          1234,
	          0x41ed,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x81a4,
	          0,
	          0,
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

	result = mount_fuse_filldir(
	          &entries,
	          NULL,
	          "name",
	          &stat_info,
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

	/* A filler function that fails
	 */
	entries.fail_entry_index = 0;

	result = mount_fuse_filldir(
	          &entries,
	          &fsapfs_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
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

/* Writes the synthetic image and opens the mount handle used by the fuse functions
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_tools_mount_fuse_open_mount_handle(
            libcerror_error_t **error )
{
	uint8_t *image = NULL;
	int result     = -1;

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	if( image == NULL )
	{
		return( -1 );
	}
	if( ( fsapfs_test_synthetic_image_build(
	       image,
	       FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE ) == 1 )
	 && ( fsapfs_test_synthetic_image_write_file(
	       _SYSTEM_STRING( FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	       image,
	       FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	       error ) == 1 )
	 && ( mount_handle_initialize(
	       &fsapfsmount_mount_handle,
	       error ) == 1 )
	 && ( mount_handle_open(
	       fsapfsmount_mount_handle,
	       _SYSTEM_STRING( FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	       error ) == 1 ) )
	{
		result = 1;
	}
	memory_free(
	 image );

	return( result );
}

/* Tests the fuse operations on the synthetic image
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_mount_fuse_operations(
     void )
{
	const char *expected_names[ 8 ] = {
		".", "..", "compressed.txt", "devnode", "empty.txt", "hello.txt", "link.txt", "subdir" };

	fsapfs_test_tools_mount_fuse_entries_t entries;
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;
	char buffer[ 64 ];

	libcerror_error_t *error = NULL;
	int entry_index          = 0;
	int result               = 0;

	result = fsapfs_test_tools_mount_fuse_open_mount_handle(
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr
	 */
	result = fsapfs_test_tools_mount_fuse_getattr(
	          "/hello.txt",
	          &stat_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_size",
	 (int) stat_info.FSAPFS_TEST_STAT_SIZE,
	 13 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "st_mode",
	 (uint32_t) stat_info.FSAPFS_TEST_STAT_MODE,
	 (uint32_t) 0x81a4 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_nlink",
	 (int) stat_info.FSAPFS_TEST_STAT_NLINK,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_mtime",
	 (int) stat_info.FSAPFS_TEST_STAT_MTIME,
	 2 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_ctime",
	 (int) stat_info.FSAPFS_TEST_STAT_CTIME,
	 3 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "st_atime",
	 (int) stat_info.FSAPFS_TEST_STAT_ATIME,
	 4 );

	result = fsapfs_test_tools_mount_fuse_getattr(
	          "/missing",
	          &stat_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fsapfs_test_tools_mount_fuse_getattr(
	          NULL,
	          &stat_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsapfs_test_tools_mount_fuse_getattr(
	          "/hello.txt",
	          NULL );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_open, mount_fuse_read and mount_fuse_release
	 */
	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/hello.txt",
	          NULL );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/hello.txt",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "/missing",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          64,
	          0,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/hello.txt",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/hello.txt",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          64,
	          7,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 6 );

	result = memory_compare(
	          buffer,
	          "APFS!\n",
	          6 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          64,
	          0,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          64,
	          0,
	          NULL );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/hello.txt",
	          buffer,
	          64,
	          -1,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/hello.txt",
	          NULL );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/hello.txt",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test mount_fuse_getxattr
	 */
#if !defined( __APPLE__ )
	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "com.test.attr",
	          NULL,
	          0 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 5 );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "com.test.attr",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 5 );

	result = memory_compare(
	          buffer,
	          "val12",
	          5 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "com.test.missing",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENODATA );

	result = mount_fuse_getxattr(
	          "/missing",
	          "com.test.attr",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_getxattr(
	          NULL,
	          "com.test.attr",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          NULL,
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "com.test.attr",
	          buffer,
	          (size_t) INT_MAX + 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );
#endif /* !defined( __APPLE__ ) */

	/* Test mount_fuse_listxattr
	 */
	result = mount_fuse_listxattr(
	          "/hello.txt",
	          NULL,
	          0 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 30 );

	result = mount_fuse_listxattr(
	          "/hello.txt",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 30 );

	result = memory_compare(
	          buffer,
	          "com.test.attr\0com.test.stream",
	          30 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* A list that is too small
	 */
	result = mount_fuse_listxattr(
	          "/hello.txt",
	          buffer,
	          20 );

	FSAPFS_TEST_ASSERT_LESS_THAN_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_listxattr(
	          "/missing",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_listxattr(
	          NULL,
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_listxattr(
	          "/hello.txt",
	          NULL,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_listxattr(
	          "/hello.txt",
	          buffer,
	          (size_t) INT_MAX + 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_readlink
	 */
	result = mount_fuse_readlink(
	          "/link.txt",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "hello.txt",
	          10 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_readlink(
	          "/link.txt",
	          buffer,
	          2 );

	FSAPFS_TEST_ASSERT_LESS_THAN_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_readlink(
	          "/missing",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_readlink(
	          NULL,
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/missing",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	memory_set(
	 &entries,
	 0,
	 sizeof( fsapfs_test_tools_mount_fuse_entries_t ) );

	entries.fail_entry_index = -1;

	result = fsapfs_test_tools_mount_fuse_readdir(
	          "/",
	          &entries,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 entries.number_of_entries,
	 8 );

	for( entry_index = 0;
	     entry_index < 8;
	     entry_index++ )
	{
		result = narrow_string_compare(
		          entries.names[ entry_index ],
		          expected_names[ entry_index ],
		          narrow_string_length(
		           expected_names[ entry_index ] ) + 1 );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	FSAPFS_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 entries.file_modes[ 5 ],
	 (uint16_t) 0x81a4 );

	/* A filler function that fails for the self, parent and first sub entry
	 */
	for( entry_index = 0;
	     entry_index < 3;
	     entry_index++ )
	{
		entries.number_of_entries = 0;
		entries.fail_entry_index  = entry_index;

		result = fsapfs_test_tools_mount_fuse_readdir(
		          "/",
		          &entries,
		          &file_info );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	result = fsapfs_test_tools_mount_fuse_readdir(
	          NULL,
	          &entries,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsapfs_test_tools_mount_fuse_readdir(
	          "/",
	          &entries,
	          NULL );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* A directory that was not opened
	 */
	result = fsapfs_test_tools_mount_fuse_readdir(
	          "/",
	          &entries,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_destroy
	 */
	mount_fuse_destroy(
	 NULL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "fsapfsmount_mount_handle",
	 fsapfsmount_mount_handle );

	mount_fuse_destroy(
	 NULL );

	remove(
	 FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( fsapfsmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &fsapfsmount_mount_handle,
		 NULL );
	}
	remove(
	 FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( 0 );
}

/* Runs a fuse operation
 * If attempts_before_fail is not NULL it is set to test_number only for the duration of the operation
 * and consumed is set to 1 if the corresponding function failed
 * Returns the result of the operation
 */
static int fsapfs_test_tools_mount_fuse_run_operation(
            int operation,
            int *attempts_before_fail,
            int test_number,
            int *consumed )
{
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;
	char buffer[ 64 ];

	int result = 0;

	*consumed = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	file_info.flags = O_RDONLY;

	if( operation == 5 )
	{
		if( mount_fuse_open(
		     "/hello.txt",
		     &file_info ) != 0 )
		{
			return( -1 );
		}
	}
	if( attempts_before_fail != NULL )
	{
		*attempts_before_fail = test_number;
	}
	switch( operation )
	{
		case 0:
			result = fsapfs_test_tools_mount_fuse_getattr( "/hello.txt", &stat_info );
			break;

		case 1:
			result = mount_fuse_listxattr( "/hello.txt", buffer, 64 );
			break;

		case 2:
			result = mount_fuse_readlink( "/link.txt", buffer, 64 );
			break;

		case 3:
			result = mount_fuse_open( "/hello.txt", &file_info );
			break;

		case 4:
			result = mount_fuse_opendir( "/subdir", &file_info );
			break;

		case 5:
			result = mount_fuse_read( "/hello.txt", buffer, 64, 0, &file_info );
			break;
	}
	if( attempts_before_fail != NULL )
	{
		*consumed             = ( *attempts_before_fail == -1 );
		*attempts_before_fail = -1;
	}
	if( file_info.fh != (uint64_t) 0 )
	{
		if( operation == 4 )
		{
			mount_fuse_releasedir(
			 "/subdir",
			 &file_info );
		}
		else
		{
			mount_fuse_release(
			 "/hello.txt",
			 &file_info );
		}
	}
	return( result );
}

/* Tests the fuse operations with failing memory and read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_mount_fuse_failures(
     void )
{
	int expected_result[ 6 ] = {
		0, 30, 0, 0, 0, 13 };

	int *attempts_before_fail[ 5 ];

	libcerror_error_t *error = NULL;
	int consumed             = 0;
	int function_index       = 0;
	int number_of_functions  = 0;
	int operation            = 0;
	int result               = 0;
	int test_number          = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_malloc_attempts_before_fail;
#if defined( OPTIMIZATION_DISABLED )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_memset_attempts_before_fail;
#endif
#endif
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail;
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	attempts_before_fail[ number_of_functions++ ] = &fsapfs_test_pthread_rwlock_unlock_attempts_before_fail;
#endif
#endif
	result = fsapfs_test_tools_mount_fuse_open_mount_handle(
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( operation = 0;
	     operation < 6;
	     operation++ )
	{
		for( function_index = 0;
		     function_index < number_of_functions;
		     function_index++ )
		{
			test_number = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
			/* The result of mount_fuse_getattr depends on errno if its first memset fails
			 */
			if( ( operation == 0 )
			 && ( attempts_before_fail[ function_index ] == &fsapfs_test_memset_attempts_before_fail ) )
			{
				test_number = 1;
			}
#endif
			for( ;
			     test_number < 10000;
			     test_number++ )
			{
				result = fsapfs_test_tools_mount_fuse_run_operation(
				          operation,
				          attempts_before_fail[ function_index ],
				          test_number,
				          &consumed );

				if( consumed == 0 )
				{
					break;
				}
				if( result >= 0 )
				{
					FSAPFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 expected_result[ operation ] );
				}
			}
			FSAPFS_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 10000 );

			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 expected_result[ operation ] );
		}
	}
	mount_fuse_destroy(
	 NULL );

	remove(
	 FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	mount_fuse_destroy(
	 NULL );

	remove(
	 FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( 0 );
}

/* Tests the fuse operations without mount handle, with a name that is not valid and with a
 * file of which the size is out of bounds
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_mount_fuse_invalid_values(
     void )
{
	fsapfs_test_tools_mount_fuse_entries_t entries;
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;
	char buffer[ 64 ];

	libcerror_error_t *error = NULL;
	uint8_t *image           = NULL;
	size_t data_offset       = 0;
	int result               = 0;

	/* Without mount handle every lookup of a path fails
	 */
#if !defined( __APPLE__ )
	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "com.test.attr",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#endif
	result = mount_fuse_listxattr(
	          "/hello.txt",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_readlink(
	          "/link.txt",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fsapfs_test_tools_mount_fuse_open_mount_handle(
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	/* A name that is not valid UTF-8
	 */
	result = mount_fuse_getxattr(
	          "/hello.txt",
	          "\xff",
	          buffer,
	          64 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );
#endif
	mount_fuse_destroy(
	 NULL );

	/* Give "compressed.txt" an uncompressed data size that is out of bounds, the size is
	 * stored after the signature and compression method of the compressed data header
	 */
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

	for( data_offset = 7 * 4096;
	     data_offset < ( 8 * 4096 ) - 16;
	     data_offset++ )
	{
		if( memory_compare(
		     &( image[ data_offset ] ),
		     "fpmc",
		     4 ) == 0 )
		{
			break;
		}
	}
	memory_set(
	 &( image[ data_offset + 8 ] ),
	 0xff,
	 8 );

	/* A size larger than INT64_MAX, that is not the value that indicates it was not determined
	 */
	image[ data_offset + 15 ] = 0xf0;

	fsapfs_test_synthetic_image_set_block_checksum(
	 &( image[ 7 * 4096 ] ) );

	result = fsapfs_test_synthetic_image_write_file(
	          _SYSTEM_STRING( FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	image = NULL;

	result = mount_handle_initialize(
	          &fsapfsmount_mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          fsapfsmount_mount_handle,
	          _SYSTEM_STRING( FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_tools_mount_fuse_getattr(
	          "/compressed.txt",
	          &stat_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	memory_set(
	 &entries,
	 0,
	 sizeof( fsapfs_test_tools_mount_fuse_entries_t ) );

	entries.fail_entry_index = -1;

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fsapfs_test_tools_mount_fuse_readdir(
	          "/",
	          &entries,
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	remove(
	 FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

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
	mount_fuse_destroy(
	 NULL );

	remove(
	 FSAPFS_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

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

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	FSAPFS_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 fsapfs_test_tools_mount_fuse_set_stat_info );

	FSAPFS_TEST_RUN(
	 "mount_fuse_operations",
	 fsapfs_test_tools_mount_fuse_operations );

	FSAPFS_TEST_RUN(
	 "mount_fuse_failures",
	 fsapfs_test_tools_mount_fuse_failures );

	FSAPFS_TEST_RUN(
	 "mount_fuse_invalid_values",
	 fsapfs_test_tools_mount_fuse_invalid_values );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
#else
	return( EXIT_SUCCESS );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */
}
