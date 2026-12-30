/*
 * Library file_entry type test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsrefs_test_functions.h"
#include "fsrefs_test_libbfio.h"
#include "fsrefs_test_libcerror.h"
#include "fsrefs_test_libfsrefs.h"
#include "fsrefs_test_macros.h"
#include "fsrefs_test_memory.h"
#include "fsrefs_test_rwlock.h"
#include "fsrefs_test_unused.h"

#include "../libfsrefs/libfsrefs_directory_entry.h"
#include "../libfsrefs/libfsrefs_directory_object.h"
#include "../libfsrefs/libfsrefs_file_entry.h"
#include "../libfsrefs/libfsrefs_file_system.h"
#include "../libfsrefs/libfsrefs_io_handle.h"
#include "../libfsrefs/libfsrefs_ministore_node.h"
#include "../libfsrefs/libfsrefs_objects_tree.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

/* Helper to open synthetic volume internals for file_entry tests
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_file_entry_open_synthetic(
     uint8_t **volume_data,
     libbfio_handle_t **file_io_handle,
     libfsrefs_io_handle_t **io_handle,
     libfsrefs_file_system_t **file_system,
     libfsrefs_objects_tree_t **objects_tree,
     libcerror_error_t **error )
{
	size_t volume_data_size = 0;
	int result              = 0;

	result = fsrefs_test_build_synthetic_volume_data(
	          volume_data,
	          &volume_data_size,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = fsrefs_test_open_file_io_handle(
	          file_io_handle,
	          *volume_data,
	          volume_data_size,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfsrefs_io_handle_initialize(
	          io_handle,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	( *io_handle )->volume_size          = (size64_t) volume_data_size;
	( *io_handle )->major_format_version = 1;
	( *io_handle )->minor_format_version = 2;
	( *io_handle )->bytes_per_sector     = 512;
	( *io_handle )->cluster_block_size   = 16384;
	( *io_handle )->metadata_block_size  = 16384;

	result = libfsrefs_file_system_initialize(
	          file_system,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfsrefs_file_system_read_superblock(
	          *file_system,
	          *io_handle,
	          *file_io_handle,
	          30 * 16384,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfsrefs_file_system_read_checkpoints(
	          *file_system,
	          *io_handle,
	          *file_io_handle,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfsrefs_objects_tree_initialize(
	          objects_tree,
	          *file_system,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfsrefs_objects_tree_read(
	          *objects_tree,
	          *io_handle,
	          *file_io_handle,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( *objects_tree != NULL )
	{
		libfsrefs_objects_tree_free(
		 objects_tree,
		 NULL );
	}
	if( *file_system != NULL )
	{
		libfsrefs_file_system_free(
		 file_system,
		 NULL );
	}
	if( *io_handle != NULL )
	{
		libfsrefs_io_handle_free(
		 io_handle,
		 NULL );
	}
	if( *file_io_handle != NULL )
	{
		fsrefs_test_close_file_io_handle(
		 file_io_handle,
		 NULL );
	}
	if( *volume_data != NULL )
	{
		memory_free(
		 *volume_data );

		*volume_data = NULL;
	}
	return( -1 );
}

/* Tests the libfsrefs_file_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_entry_initialize(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libfsrefs_file_entry_t *file_entry     = NULL;
	libfsrefs_file_system_t *file_system   = NULL;
	libfsrefs_io_handle_t *io_handle       = NULL;
	libfsrefs_objects_tree_t *objects_tree = NULL;
	uint8_t *volume_data                   = NULL;
	int result                             = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 2;
	int number_of_memset_fail_tests        = 1;
	int test_number                        = 0;
#endif

	/* Initialize test
	 */
	result = fsrefs_test_file_entry_open_synthetic(
	          &volume_data,
	          &file_io_handle,
	          &io_handle,
	          &file_system,
	          &objects_tree,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsrefs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_file_entry_free(
	          &file_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_file_entry_initialize(
	          NULL,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsrefs_file_entry_t *) 0x12345678UL;

	result = libfsrefs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	file_entry = NULL;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_initialize(
	          &file_entry,
	          NULL,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_file_entry_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          file_io_handle,
		          objects_tree,
		          NULL,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsrefs_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			FSREFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSREFS_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSREFS_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libfsrefs_file_entry_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_file_entry_initialize(
		          &file_entry,
		          io_handle,
		          file_io_handle,
		          objects_tree,
		          NULL,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsrefs_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			FSREFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSREFS_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSREFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

#if defined( HAVE_FSREFS_TEST_RWLOCK_HOOK )

	/* Test libfsrefs_file_entry_initialize with pthread_rwlock_init failing
	 */
	fsrefs_test_pthread_rwlock_init_attempts_before_fail = 0;

	result = libfsrefs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	if( fsrefs_test_pthread_rwlock_init_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_init_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			libfsrefs_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) */

	/* Clean up
	 */
	libfsrefs_objects_tree_free(
	 &objects_tree,
	 NULL );
	libfsrefs_file_system_free(
	 &file_system,
	 NULL );
	libfsrefs_io_handle_free(
	 &io_handle,
	 NULL );
	fsrefs_test_close_file_io_handle(
	 &file_io_handle,
	 NULL );
	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( objects_tree != NULL )
	{
		libfsrefs_objects_tree_free(
		 &objects_tree,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsrefs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsrefs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fsrefs_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests the libfsrefs_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_entry_free(
     void )
{
	libcerror_error_t *error               = NULL;
	int result                             = 0;

#if defined( HAVE_FSREFS_TEST_RWLOCK_HOOK )
	libbfio_handle_t *file_io_handle       = NULL;
	libfsrefs_file_entry_t *file_entry     = NULL;
	libfsrefs_file_system_t *file_system   = NULL;
	libfsrefs_io_handle_t *io_handle       = NULL;
	libfsrefs_objects_tree_t *objects_tree = NULL;
	uint8_t *volume_data                   = NULL;
#endif

	/* Test error cases
	 */
	result = libfsrefs_file_entry_free(
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSREFS_TEST_RWLOCK_HOOK )

	result = fsrefs_test_file_entry_open_synthetic(
	          &volume_data,
	          &file_io_handle,
	          &io_handle,
	          &file_system,
	          &objects_tree,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libfsrefs_file_entry_free with pthread_rwlock_destroy failing
	 */
	fsrefs_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfsrefs_file_entry_free(
	          &file_entry,
	          &error );

	if( fsrefs_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_destroy_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	libfsrefs_objects_tree_free(
	 &objects_tree,
	 NULL );
	libfsrefs_file_system_free(
	 &file_system,
	 NULL );
	libfsrefs_io_handle_free(
	 &io_handle,
	 NULL );
	fsrefs_test_close_file_io_handle(
	 &file_io_handle,
	 NULL );
	memory_free(
	 volume_data );

	volume_data = NULL;

#endif /* defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_FSREFS_TEST_RWLOCK_HOOK )
	if( file_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( objects_tree != NULL )
	{
		libfsrefs_objects_tree_free(
		 &objects_tree,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsrefs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsrefs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fsrefs_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
#endif /* defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) */

	return( 0 );
}

/* Tests the libfsrefs_internal_file_entry_get_directory_object function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_internal_file_entry_get_directory_object(
     void )
{
	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfsrefs_directory_entry_t *directory_entry = NULL;
	libfsrefs_file_entry_t *file_entry           = NULL;
	libfsrefs_file_system_t *file_system         = NULL;
	libfsrefs_io_handle_t *io_handle             = NULL;
	libfsrefs_objects_tree_t *objects_tree       = NULL;
	uint8_t *volume_data                         = NULL;
	int result                                   = 0;

	/* Initialize test
	 */
	result = fsrefs_test_file_entry_open_synthetic(
	          &volume_data,
	          &file_io_handle,
	          &io_handle,
	          &file_system,
	          &objects_tree,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsrefs_internal_file_entry_get_directory_object(
	          NULL,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Directory object already set
	 */
	result = libfsrefs_internal_file_entry_get_directory_object(
	          (libfsrefs_internal_file_entry_t *) file_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Directory entry with non-existent object identifier
	 */
	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry->entry_type        = 2;
	directory_entry->object_identifier = 0x00009999UL;

	result = libfsrefs_file_entry_free(
	          &file_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_entry_initialize(
	          &file_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libfsrefs_directory_entry_free(
	 &directory_entry,
	 NULL );
	libfsrefs_objects_tree_free(
	 &objects_tree,
	 NULL );
	libfsrefs_file_system_free(
	 &file_system,
	 NULL );
	libfsrefs_io_handle_free(
	 &io_handle,
	 NULL );
	fsrefs_test_close_file_io_handle(
	 &file_io_handle,
	 NULL );
	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_entry != NULL )
	{
		libfsrefs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( objects_tree != NULL )
	{
		libfsrefs_objects_tree_free(
		 &objects_tree,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsrefs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsrefs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fsrefs_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests the libfsrefs_file_entry getters and sub file entry traversal
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_entry_getters(
     void )
{
	uint16_t utf16_name[ 64 ];
	uint8_t utf8_name[ 64 ];

	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libfsrefs_file_entry_t *file_entry      = NULL;
	libfsrefs_file_entry_t *nested_entry    = NULL;
	libfsrefs_file_entry_t *root_entry      = NULL;
	libfsrefs_file_entry_t *subdir_entry    = NULL;
	libfsrefs_file_system_t *file_system    = NULL;
	libfsrefs_io_handle_t *io_handle        = NULL;
	libfsrefs_ministore_node_t *saved_node  = NULL;
	libfsrefs_objects_tree_t *objects_tree  = NULL;
	uint8_t *volume_data                    = NULL;
	size_t utf16_name_size                  = 0;
	size_t utf8_name_size                   = 0;
	uint64_t filetime                       = 0;
	uint32_t file_attribute_flags           = 0;
	int number_of_sub_file_entries          = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = fsrefs_test_file_entry_open_synthetic(
	          &volume_data,
	          &file_io_handle,
	          &io_handle,
	          &file_system,
	          &objects_tree,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_entry_initialize(
	          &root_entry,
	          io_handle,
	          file_io_handle,
	          objects_tree,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Root directory has no directory_entry, so metadata getters return 0
	 */
	result = libfsrefs_file_entry_get_creation_time(
	          root_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_modification_time(
	          root_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_access_time(
	          root_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_entry_modification_time(
	          root_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_file_attribute_flags(
	          root_entry,
	          &file_attribute_flags,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_utf8_name_size(
	          root_entry,
	          &utf8_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_utf8_name(
	          root_entry,
	          utf8_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_utf16_name_size(
	          root_entry,
	          &utf16_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_utf16_name(
	          root_entry,
	          utf16_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test sub file entry enumeration on root directory
	 */
	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_file_entries,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 2 );

	/* Sub-entry 0: "subdir"
	 */
	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &subdir_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "subdir_entry",
	 subdir_entry );

	result = libfsrefs_file_entry_get_creation_time(
	          subdir_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "filetime",
	 filetime,
	 (uint64_t) 0x01d0000000000010ULL );

	result = libfsrefs_file_entry_get_modification_time(
	          subdir_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "filetime",
	 filetime,
	 (uint64_t) 0x01d0000000000020ULL );

	result = libfsrefs_file_entry_get_entry_modification_time(
	          subdir_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "filetime",
	 filetime,
	 (uint64_t) 0x01d0000000000030ULL );

	result = libfsrefs_file_entry_get_access_time(
	          subdir_entry,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "filetime",
	 filetime,
	 (uint64_t) 0x01d0000000000040ULL );

	result = libfsrefs_file_entry_get_file_attribute_flags(
	          subdir_entry,
	          &file_attribute_flags,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT32(
	 "file_attribute_flags",
	 file_attribute_flags,
	 (uint32_t) 0x00000010UL );

	result = libfsrefs_file_entry_get_utf8_name_size(
	          subdir_entry,
	          &utf8_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_name_size",
	 utf8_name_size,
	 (size_t) 7 );

	result = libfsrefs_file_entry_get_utf8_name(
	          subdir_entry,
	          utf8_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          (char *) utf8_name,
	          "subdir",
	          7 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_get_utf16_name_size(
	          subdir_entry,
	          &utf16_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_name_size",
	 utf16_name_size,
	 (size_t) 7 );

	result = libfsrefs_file_entry_get_utf16_name(
	          subdir_entry,
	          utf16_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_name[ 0 ]",
	 utf16_name[ 0 ],
	 (uint16_t) 's' );

	/* Check nested sub-entry inside "subdir"
	 */
	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          subdir_entry,
	          &number_of_sub_file_entries,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 1 );

	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          subdir_entry,
	          0,
	          &nested_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "nested_entry",
	 nested_entry );

	result = libfsrefs_file_entry_get_utf8_name(
	          nested_entry,
	          utf8_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          (char *) utf8_name,
	          "nested.txt",
	          11 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_file_entry_free(
	          &nested_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Sub-entry 1: "file.txt" (regular file, directory_object == NULL)
	 */
	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          1,
	          &file_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 0 );

	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &nested_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "nested_entry",
	 nested_entry );

	/* Test error cases on all getters
	 */
	result = libfsrefs_file_entry_get_creation_time(
	          NULL,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_creation_time(
	          subdir_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_modification_time(
	          NULL,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_modification_time(
	          subdir_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_access_time(
	          NULL,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_access_time(
	          subdir_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_entry_modification_time(
	          NULL,
	          &filetime,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_entry_modification_time(
	          subdir_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_file_attribute_flags(
	          NULL,
	          &file_attribute_flags,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_file_attribute_flags(
	          subdir_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf8_name_size(
	          subdir_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf8_name(
	          NULL,
	          utf8_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf8_name(
	          subdir_entry,
	          NULL,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf8_name(
	          subdir_entry,
	          utf8_name,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf16_name_size(
	          NULL,
	          &utf16_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf16_name_size(
	          subdir_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf16_name(
	          NULL,
	          utf16_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf16_name(
	          subdir_entry,
	          NULL,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_utf16_name(
	          subdir_entry,
	          utf16_name,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_file_entries,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &nested_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	nested_entry = (libfsrefs_file_entry_t *) 0x12345678UL;

	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &nested_entry,
	          &error );

	nested_entry = NULL;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          99,
	          &nested_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_number_of_sub_file_entries when directory_object has missing root_node
	 */
	saved_node = ( (libfsrefs_internal_file_entry_t *) root_entry )->directory_object->root_node;
	( (libfsrefs_internal_file_entry_t *) root_entry )->directory_object->root_node = NULL;

	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_file_entries,
	          &error );

	( (libfsrefs_internal_file_entry_t *) root_entry )->directory_object->root_node = saved_node;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSREFS_TEST_MEMORY )

	/* Test get_sub_file_entry_by_index with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &nested_entry,
	          &error );

	if( fsrefs_test_malloc_attempts_before_fail != -1 )
	{
		fsrefs_test_malloc_attempts_before_fail = -1;

		if( nested_entry != NULL )
		{
			libfsrefs_file_entry_free(
			 &nested_entry,
			 NULL );
		}
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

#if defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test getters with pthread_rwlock_rdlock and pthread_rwlock_unlock failing
	 */
	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_creation_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_creation_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_modification_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_modification_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_access_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_access_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_entry_modification_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_entry_modification_time(
	          subdir_entry,
	          &filetime,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_file_attribute_flags(
	          subdir_entry,
	          &file_attribute_flags,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_file_attribute_flags(
	          subdir_entry,
	          &file_attribute_flags,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf8_name_size(
	          subdir_entry,
	          &utf8_name_size,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf8_name_size(
	          subdir_entry,
	          &utf8_name_size,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf8_name(
	          subdir_entry,
	          utf8_name,
	          64,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf8_name(
	          subdir_entry,
	          utf8_name,
	          64,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf16_name_size(
	          subdir_entry,
	          &utf16_name_size,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf16_name_size(
	          subdir_entry,
	          &utf16_name_size,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf16_name(
	          subdir_entry,
	          utf16_name,
	          64,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_utf16_name(
	          subdir_entry,
	          utf16_name,
	          64,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_file_entries,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &number_of_sub_file_entries,
	          &error );
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          1,
	          &nested_entry,
	          &error );
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( nested_entry != NULL )
		{
			libfsrefs_file_entry_free(
			 &nested_entry,
			 NULL );
		}
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
	result = libfsrefs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          1,
	          &nested_entry,
	          &error );
	if( nested_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &nested_entry,
		 NULL );
	}
	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

	/* Clean up (free child entries before parent)
	 */
	libfsrefs_file_entry_free(
	 &file_entry,
	 NULL );
	libfsrefs_file_entry_free(
	 &subdir_entry,
	 NULL );
	libfsrefs_file_entry_free(
	 &root_entry,
	 NULL );
	libfsrefs_objects_tree_free(
	 &objects_tree,
	 NULL );
	libfsrefs_file_system_free(
	 &file_system,
	 NULL );
	libfsrefs_io_handle_free(
	 &io_handle,
	 NULL );
	fsrefs_test_close_file_io_handle(
	 &file_io_handle,
	 NULL );
	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( nested_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &nested_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( subdir_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &subdir_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( objects_tree != NULL )
	{
		libfsrefs_objects_tree_free(
		 &objects_tree,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsrefs_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsrefs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		fsrefs_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSREFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSREFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSREFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSREFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSREFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSREFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

	FSREFS_TEST_RUN(
	 "libfsrefs_file_entry_initialize",
	 fsrefs_test_file_entry_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_file_entry_free",
	 fsrefs_test_file_entry_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_internal_file_entry_get_directory_object",
	 fsrefs_test_internal_file_entry_get_directory_object );

	FSREFS_TEST_RUN(
	 "libfsrefs_file_entry_getters",
	 fsrefs_test_file_entry_getters );

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
