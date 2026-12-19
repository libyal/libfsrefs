/*
 * Library directory_object type test program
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
#include "fsrefs_test_unused.h"

#include "../libfsrefs/libfsrefs_directory_entry.h"
#include "../libfsrefs/libfsrefs_directory_object.h"
#include "../libfsrefs/libfsrefs_file_system.h"
#include "../libfsrefs/libfsrefs_io_handle.h"
#include "../libfsrefs/libfsrefs_ministore_node.h"
#include "../libfsrefs/libfsrefs_node_record.h"
#include "../libfsrefs/libfsrefs_objects_tree.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

/* Tests the libfsrefs_directory_object_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_object_initialize(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsrefs_directory_object_t *directory_object = NULL;
	libfsrefs_file_system_t *file_system           = NULL;
	libfsrefs_io_handle_t *io_handle               = NULL;
	libfsrefs_objects_tree_t *objects_tree         = NULL;
	int result                                     = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 8;
	int number_of_memset_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Initialize test
	 */
	result = libfsrefs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	io_handle->metadata_block_size  = 16384;
	io_handle->major_format_version = 1;
	io_handle->volume_size          = 2080374784;

	result = libfsrefs_file_system_initialize(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_objects_tree_initialize(
	          &objects_tree,
	          file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "objects_tree",
	 objects_tree );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          (uint64_t) 0x00000701UL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_object",
	 directory_object );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "directory_object",
	 directory_object );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_object_initialize(
	          NULL,
	          io_handle,
	          objects_tree,
	          (uint64_t) 0x00000701UL,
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

	directory_object = (libfsrefs_directory_object_t *) 0x12345678UL;

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          (uint64_t) 0x00000701UL,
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

	directory_object = NULL;

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          NULL,
	          objects_tree,
	          (uint64_t) 0x00000701UL,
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

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          NULL,
	          (uint64_t) 0x00000701UL,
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
		/* Test libfsrefs_directory_object_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_directory_object_initialize(
		          &directory_object,
		          io_handle,
		          objects_tree,
		          (uint64_t) 0x00000701UL,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( directory_object != NULL )
			{
				libfsrefs_directory_object_free(
				 &directory_object,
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
			 "directory_object",
			 directory_object );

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
		/* Test libfsrefs_directory_object_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_directory_object_initialize(
		          &directory_object,
		          io_handle,
		          objects_tree,
		          (uint64_t) 0x00000701UL,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( directory_object != NULL )
			{
				libfsrefs_directory_object_free(
				 &directory_object,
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
			 "directory_object",
			 directory_object );

			FSREFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsrefs_objects_tree_free(
	          &objects_tree,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "objects_tree",
	 objects_tree );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_io_handle_free(
	          &io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_object != NULL )
	{
		libfsrefs_directory_object_free(
		 &directory_object,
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
	return( 0 );
}

/* Tests the libfsrefs_directory_object_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_object_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsrefs_directory_object_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_directory_object_read, branch traversal, and entry getters
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_object_read(
     void )
{
	libbfio_handle_t *file_io_handle               = NULL;
	libcerror_error_t *error                       = NULL;
	libfsrefs_directory_entry_t *directory_entry   = NULL;
	libfsrefs_directory_object_t *directory_object = NULL;
	libfsrefs_file_system_t *file_system           = NULL;
	libfsrefs_file_system_t *saved_file_system     = NULL;
	libfsrefs_io_handle_t *io_handle               = NULL;
	libfsrefs_node_record_t *node_record           = NULL;
	libfsrefs_objects_tree_t *objects_tree         = NULL;
	const uint8_t *saved_key_data                  = NULL;
	uint8_t *volume_data                           = NULL;
	size_t volume_data_size                        = 0;
	int number_of_directory_entries                = 0;
	int result                                     = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 10;
	int test_number                                = 0;
#endif

	/* Initialize test
	 */
	result = fsrefs_test_build_synthetic_volume_data(
	          &volume_data,
	          &volume_data_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsrefs_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          volume_data_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->major_format_version = 1;
	io_handle->metadata_block_size  = 16384;
	io_handle->volume_size          = (size64_t) volume_data_size;

	result = libfsrefs_file_system_initialize(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_system_read_superblock(
	          file_system,
	          io_handle,
	          file_io_handle,
	          30 * 16384,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_system_read_checkpoints(
	          file_system,
	          io_handle,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_objects_tree_initialize(
	          &objects_tree,
	          file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_objects_tree_read(
	          objects_tree,
	          io_handle,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading root directory object (leaf root, 0x00000600 -> 2 entries)
	 */
	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00000600ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test getters before read (missing root_node)
	 */
	result = libfsrefs_directory_object_get_number_of_directory_entries(
	          directory_object,
	          &number_of_directory_entries,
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

	result = libfsrefs_directory_object_get_directory_entry_by_index(
	          directory_object,
	          0,
	          &directory_entry,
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

	/* Test check_if_node_block_first_read (first read ok, second read fails)
	 */
	result = libfsrefs_directory_object_check_if_node_block_first_read(
	          directory_object,
	          directory_object->node_block_tree,
	          35,
	          35 * 16384,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_directory_object_check_if_node_block_first_read(
	          directory_object,
	          directory_object->node_block_tree,
	          35,
	          35 * 16384,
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

	result = libfsrefs_directory_object_check_if_node_block_first_read(
	          NULL,
	          directory_object->node_block_tree,
	          35,
	          35 * 16384,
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

	/* Test check_if_node_block_first_read with invalid block offset (-1)
	 */
	result = libfsrefs_directory_object_check_if_node_block_first_read(
	          directory_object,
	          directory_object->node_block_tree,
	          35,
	          -1,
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

	/* Test check_if_node_block_first_read with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_directory_object_check_if_node_block_first_read(
	          directory_object,
	          directory_object->node_block_tree,
	          36,
	          36 * 16384,
	          &error );

	if( fsrefs_test_malloc_attempts_before_fail != -1 )
	{
		fsrefs_test_malloc_attempts_before_fail = -1;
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

	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already read error case
	 */
	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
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

	/* Test getters after read
	 */
	result = libfsrefs_directory_object_get_number_of_directory_entries(
	          directory_object,
	          &number_of_directory_entries,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_directory_entries",
	 number_of_directory_entries,
	 2 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_directory_object_get_directory_entry_by_index(
	          directory_object,
	          0,
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test getter error cases
	 */
	result = libfsrefs_directory_object_get_number_of_directory_entries(
	          NULL,
	          &number_of_directory_entries,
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

	result = libfsrefs_directory_object_get_number_of_directory_entries(
	          directory_object,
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

	result = libfsrefs_directory_object_get_directory_entry_by_index(
	          NULL,
	          0,
	          &directory_entry,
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

	result = libfsrefs_directory_object_get_directory_entry_by_index(
	          directory_object,
	          -1,
	          &directory_entry,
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

	result = libfsrefs_directory_object_read_node(
	          NULL,
	          io_handle,
	          file_io_handle,
	          directory_object->root_node,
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

	result = libfsrefs_directory_object_read_node(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test reading branch directory object when sub-node block is already read (cycle detection)
	 */
	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00000701ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_check_if_node_block_first_read(
	          directory_object,
	          directory_object->node_block_tree,
	          38,
	          38 * 16384,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Re-initialize root directory object for remaining checks
	 */
	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00000600ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read_node(
	          directory_object,
	          io_handle,
	          file_io_handle,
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

	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading subdirectory object (branch root 0x00000701 -> leaf block 38 -> 1 entry)
	 */
	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00000701ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_directory_object_get_number_of_directory_entries(
	          directory_object,
	          &number_of_directory_entries,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_directory_entries",
	 number_of_directory_entries,
	 1 );

	/* Test read_node error cases on leaf and branch nodes
	 */
	result = libfsrefs_ministore_node_get_record_by_index(
	          directory_object->root_node,
	          0,
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	saved_key_data        = node_record->key_data;
	node_record->key_data = NULL;

	result = libfsrefs_directory_object_read_node(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          directory_object->root_node,
	          &error );

	node_record->key_data = saved_key_data;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test branch read_node with invalid major_format_version (block_reference_read_data fail)
	 */
	io_handle->major_format_version = 99;

	result = libfsrefs_directory_object_read_node(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          directory_object->root_node,
	          &error );

	io_handle->major_format_version = 1;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test branch read_node with missing file_system (get_block_offsets fail)
	 */
	saved_file_system         = objects_tree->file_system;
	objects_tree->file_system = NULL;

	result = libfsrefs_directory_object_read_node(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          directory_object->root_node,
	          &error );

	objects_tree->file_system = saved_file_system;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test branch read_node with NULL file_io_handle (sub_node read fail)
	 */
	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00000701ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_objects_tree_get_ministore_tree_by_identifier(
	          objects_tree,
	          io_handle,
	          file_io_handle,
	          0x00000701ULL,
	          &( directory_object->root_node ),
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read_node(
	          directory_object,
	          io_handle,
	          NULL,
	          directory_object->root_node,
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

	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test recursive branch read_node with corrupt leaf record in block 38
	 */
	volume_data[ ( 38 * 16384 ) + 48 + 40 + 32 + 6 ] = 4;

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00000701ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
	          &error );

	volume_data[ ( 38 * 16384 ) + 48 + 40 + 32 + 6 ] = 24;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSREFS_TEST_MEMORY )

	/* Test leaf read_node with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libfsrefs_directory_object_initialize(
		          &directory_object,
		          io_handle,
		          objects_tree,
		          0x00000600ULL,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsrefs_objects_tree_get_ministore_tree_by_identifier(
		          objects_tree,
		          io_handle,
		          file_io_handle,
		          0x00000600ULL,
		          &( directory_object->root_node ),
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_directory_object_read_node(
		          directory_object,
		          io_handle,
		          file_io_handle,
		          directory_object->root_node,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;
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
		result = libfsrefs_directory_object_free(
		          &directory_object,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test branch read_node with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libfsrefs_directory_object_initialize(
		          &directory_object,
		          io_handle,
		          objects_tree,
		          0x00000701ULL,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsrefs_objects_tree_get_ministore_tree_by_identifier(
		          objects_tree,
		          io_handle,
		          file_io_handle,
		          0x00000701ULL,
		          &( directory_object->root_node ),
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_directory_object_read_node(
		          directory_object,
		          io_handle,
		          file_io_handle,
		          directory_object->root_node,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;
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
		result = libfsrefs_directory_object_free(
		          &directory_object,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	/* Test directory_object_read error cases (NULL, missing object, missing is_root flag)
	 */
	result = libfsrefs_directory_object_read(
	          NULL,
	          io_handle,
	          file_io_handle,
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

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00009999ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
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

	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing is_root flag on block 35
	 */
	volume_data[ ( 35 * 16384 ) + 48 + 40 + 13 ] = 0x00;

	result = libfsrefs_directory_object_initialize(
	          &directory_object,
	          io_handle,
	          objects_tree,
	          0x00000600ULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_object_read(
	          directory_object,
	          io_handle,
	          file_io_handle,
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
	result = libfsrefs_directory_object_free(
	          &directory_object,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_objects_tree_free(
	          &objects_tree,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_io_handle_free(
	          &io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsrefs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_object != NULL )
	{
		libfsrefs_directory_object_free(
		 &directory_object,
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
		libbfio_handle_free(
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
	 "libfsrefs_directory_object_initialize",
	 fsrefs_test_directory_object_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_directory_object_free",
	 fsrefs_test_directory_object_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_directory_object_read",
	 fsrefs_test_directory_object_read );

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
