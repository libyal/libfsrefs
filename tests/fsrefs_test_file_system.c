/*
 * Library file_system type test program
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
#include <byte_stream.h>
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

#include "../libfsrefs/libfsrefs_block_reference.h"
#include "../libfsrefs/libfsrefs_file_system.h"
#include "../libfsrefs/libfsrefs_io_handle.h"
#include "../libfsrefs/libfsrefs_ministore_node.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

/* Tests the libfsrefs_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_system_initialize(
     void )
{
	libcerror_error_t *error             = NULL;
	libfsrefs_file_system_t *file_system = NULL;
	int result                           = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 1;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Test regular cases
	 */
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

	/* Test error cases
	 */
	result = libfsrefs_file_system_initialize(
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

	file_system = (libfsrefs_file_system_t *) 0x12345678UL;

	result = libfsrefs_file_system_initialize(
	          &file_system,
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

	file_system = NULL;

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_file_system_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_file_system_initialize(
		          &file_system,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsrefs_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
		/* Test libfsrefs_file_system_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_file_system_initialize(
		          &file_system,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsrefs_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

			FSREFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		libfsrefs_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_system_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsrefs_file_system_free(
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

/* Tests the libfsrefs_file_system_read_superblock function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_system_read_superblock(
     void )
{
	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libfsrefs_file_system_t *file_system = NULL;
	libfsrefs_io_handle_t *io_handle     = NULL;
	uint8_t *volume_data                 = NULL;
	size_t volume_data_size              = 0;
	int result                           = 0;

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

	result = libfsrefs_file_system_initialize(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already set error case
	 */
	result = libfsrefs_file_system_read_superblock(
	          file_system,
	          io_handle,
	          file_io_handle,
	          30 * 16384,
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

	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsrefs_file_system_initialize(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_file_system_read_superblock(
	          NULL,
	          io_handle,
	          file_io_handle,
	          30 * 16384,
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

	result = libfsrefs_file_system_read_superblock(
	          file_system,
	          io_handle,
	          NULL,
	          30 * 16384,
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

	/* Test libfsrefs_file_system_read_superblock with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_file_system_read_superblock(
	          file_system,
	          io_handle,
	          file_io_handle,
	          30 * 16384,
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

	/* Clean up
	 */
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

/* Tests the libfsrefs_file_system_read_checkpoints and container trees functions
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_system_read_checkpoints(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libfsrefs_file_system_t *file_system   = NULL;
	libfsrefs_io_handle_t *io_handle       = NULL;
	libfsrefs_ministore_node_t *root_node  = NULL;
	uint8_t *volume_data                   = NULL;
	size_t volume_data_size                = 0;
	int number_of_ministore_trees          = 0;
	int result                             = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 16;
	int test_number                        = 0;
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

	result = libfsrefs_file_system_initialize(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test missing superblock error case
	 */
	result = libfsrefs_file_system_read_checkpoints(
	          file_system,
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

	/* Test regular read_superblock + read_checkpoints (primary seq > secondary seq)
	 */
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test checkpoint already set error case
	 */
	result = libfsrefs_file_system_read_checkpoints(
	          file_system,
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

	/* Test read_container_trees
	 */
	result = libfsrefs_file_system_read_container_trees(
	          file_system,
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

	/* Test get_number_of_ministore_trees
	 */
	result = libfsrefs_file_system_get_number_of_ministore_trees(
	          file_system,
	          &number_of_ministore_trees,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_ministore_trees",
	 number_of_ministore_trees,
	 9 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_ministore_tree
	 */
	result = libfsrefs_file_system_get_ministore_tree(
	          file_system,
	          io_handle,
	          file_io_handle,
	          0,
	          &root_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "root_node",
	 root_node );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_ministore_node_free(
	          &root_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on getters and read_container_trees
	 */
	result = libfsrefs_file_system_read_container_trees(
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

	result = libfsrefs_file_system_get_number_of_ministore_trees(
	          NULL,
	          &number_of_ministore_trees,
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

	result = libfsrefs_file_system_get_number_of_ministore_trees(
	          file_system,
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

	result = libfsrefs_file_system_get_ministore_tree(
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          &root_node,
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

	result = libfsrefs_file_system_get_ministore_tree(
	          file_system,
	          io_handle,
	          file_io_handle,
	          0,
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

	result = libfsrefs_file_system_get_ministore_tree(
	          file_system,
	          io_handle,
	          file_io_handle,
	          99,
	          &root_node,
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

	result = libfsrefs_file_system_get_ministore_tree(
	          file_system,
	          NULL,
	          file_io_handle,
	          0,
	          &root_node,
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

	result = libfsrefs_file_system_get_ministore_tree(
	          file_system,
	          io_handle,
	          NULL,
	          0,
	          &root_node,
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

	/* Test read_container_trees with missing is_root flag on block 37
	 */
	volume_data[ ( 37 * 16384 ) + 48 + 40 + 13 ] = 0x00;

	result = libfsrefs_file_system_read_container_trees(
	          file_system,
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

	volume_data[ ( 37 * 16384 ) + 48 + 40 + 13 ] = 0x02;

	/* Test read_container_trees with tree 8 missing is_root flag (point tree 8 to block 38)
	 */
	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ ( 31 * 16384 ) + 184 + ( 8 * 24 ) ] ),
	 (uint64_t) 38 );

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

	result = libfsrefs_file_system_read_container_trees(
	          file_system,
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

	/* Test read_container_trees with tree 8 unreadable (point tree 8 to zeroed block 39)
	 */
	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ ( 31 * 16384 ) + 184 + ( 8 * 24 ) ] ),
	 (uint64_t) 39 );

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

	result = libfsrefs_file_system_read_container_trees(
	          file_system,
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

#if defined( HAVE_FSREFS_TEST_MEMORY )

	/* Test get_ministore_tree with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_file_system_get_ministore_tree(
	          file_system,
	          io_handle,
	          file_io_handle,
	          0,
	          &root_node,
	          &error );

	if( fsrefs_test_malloc_attempts_before_fail != -1 )
	{
		fsrefs_test_malloc_attempts_before_fail = -1;

		if( root_node != NULL )
		{
			libfsrefs_ministore_node_free(
			 &root_node,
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

	/* Restore tree 8 block reference to block 37
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ ( 31 * 16384 ) + 184 + ( 8 * 24 ) ] ),
	 (uint64_t) 37 );

	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_checkpoints with corrupt secondary checkpoint (block 32)
	 */
	volume_data[ ( 32 * 16384 ) + 48 + 11 ] = 0xff;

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

	volume_data[ ( 32 * 16384 ) + 48 + 11 ] = 0;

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

	/* Test read_checkpoints with malloc failing (primary and secondary checkpoint init)
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_file_system_read_checkpoints(
		          file_system,
		          io_handle,
		          file_io_handle,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			result = libfsrefs_file_system_free(
			          &file_system,
			          &error );

			FSREFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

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
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test secondary checkpoint sequence number > primary checkpoint sequence number
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ ( 32 * 16384 ) + 64 ] ),
	 (uint64_t) 5 );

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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_checkpoints error cases
	 */
	result = libfsrefs_file_system_read_checkpoints(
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

	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	          NULL,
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

	result = libfsrefs_file_system_read_checkpoints(
	          file_system,
	          io_handle,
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

	/* Clean up
	 */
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
	if( root_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &root_node,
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

/* Tests the libfsrefs_file_system_get_block_offsets function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_file_system_get_block_offsets(
     void )
{
	libcerror_error_t *error                     = NULL;
	libfsrefs_block_reference_t *block_reference = NULL;
	libfsrefs_file_system_t *file_system         = NULL;
	libfsrefs_io_handle_t *io_handle             = NULL;
	int result                                   = 0;

	/* Initialize test
	 */
	result = libfsrefs_file_system_initialize(
	          &file_system,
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

	io_handle->metadata_block_size = 4096;
	io_handle->container_size      = 100;

	result = libfsrefs_block_reference_initialize(
	          &block_reference,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	block_reference->block_numbers[ 0 ] = 10;
	block_reference->block_numbers[ 1 ] = 250;
	block_reference->block_numbers[ 2 ] = 0;

	/* Test regular case (with container_size wrapping)
	 */
	result = libfsrefs_file_system_get_block_offsets(
	          file_system,
	          io_handle,
	          block_reference,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT64(
	 "block_reference->block_offsets[ 0 ]",
	 block_reference->block_offsets[ 0 ],
	 (off64_t) ( 10 * 4096 ) );

	FSREFS_TEST_ASSERT_EQUAL_INT64(
	 "block_reference->block_offsets[ 1 ]",
	 block_reference->block_offsets[ 1 ],
	 (off64_t) ( 50 * 4096 ) );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_file_system_get_block_offsets(
	          NULL,
	          io_handle,
	          block_reference,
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

	result = libfsrefs_file_system_get_block_offsets(
	          file_system,
	          NULL,
	          block_reference,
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

	result = libfsrefs_file_system_get_block_offsets(
	          file_system,
	          io_handle,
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

	/* Clean up
	 */
	result = libfsrefs_block_reference_free(
	          &block_reference,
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

	result = libfsrefs_file_system_free(
	          &file_system,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( block_reference != NULL )
	{
		libfsrefs_block_reference_free(
		 &block_reference,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsrefs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsrefs_file_system_free(
		 &file_system,
		 NULL );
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
	 "libfsrefs_file_system_initialize",
	 fsrefs_test_file_system_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_file_system_free",
	 fsrefs_test_file_system_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_file_system_read_superblock",
	 fsrefs_test_file_system_read_superblock );

	FSREFS_TEST_RUN(
	 "libfsrefs_file_system_read_checkpoints",
	 fsrefs_test_file_system_read_checkpoints );

	FSREFS_TEST_RUN(
	 "libfsrefs_file_system_get_block_offsets",
	 fsrefs_test_file_system_get_block_offsets );

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
