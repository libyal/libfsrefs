/*
 * Library ministore_node type test program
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
#include "../libfsrefs/libfsrefs_io_handle.h"
#include "../libfsrefs/libfsrefs_ministore_node.h"
#include "../libfsrefs/libfsrefs_node_record.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

/* Valid ministore node data with tree header (36 bytes), 8 bytes header data,
 * node header (32 bytes at offset 48), 2 records (at node offsets 32 and 56),
 * and 2 record offset entries (at node offset 80). Total size: 136 bytes.
 * Key 0: { 0x00, 0x01, 0x00, 0x00 }, Value 0: { 0xaa, 0xbb }
 * Key 1: { 0x00, 0x02, 0x00, 0x00 }, Value 1: { 0xcc, 0xdd }
 */
uint8_t fsrefs_test_ministore_node_data1[ 136 ] = {
	/* Node header offset: 48 (0x30)
	 */
	0x30, 0x00, 0x00, 0x00,
	/* Tree header (36 bytes, offset 4..39)
	 */
	0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	/* Tree header extra data (8 bytes, offset 40..47)
	 */
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
	/* Node header (32 bytes, offset 48..79):
	 * data_area_start=32, data_area_end=80, unused=0, level=0, flags=0x02,
	 * record_offsets_start=80, number_of_record_offsets=2, record_offsets_end=88
	 */
	0x20, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00,
	0x50, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Record 0 (24 bytes, node offset 32 / data offset 80):
	 * size=24, key_offset=16, key_size=4, flags=0, value_offset=20, value_size=2
	 */
	0x18, 0x00, 0x00, 0x00, 0x10, 0x00, 0x04, 0x00, 0x00, 0x00, 0x14, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x01, 0x00, 0x00, 0xaa, 0xbb, 0x00, 0x00,
	/* Record 1 (24 bytes, node offset 56 / data offset 104):
	 * size=24, key_offset=16, key_size=4, flags=0, value_offset=20, value_size=2
	 */
	0x18, 0x00, 0x00, 0x00, 0x10, 0x00, 0x04, 0x00, 0x00, 0x00, 0x14, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x02, 0x00, 0x00, 0xcc, 0xdd, 0x00, 0x00,
	/* Record offsets (8 bytes, node offset 80 / data offset 128): 32 (0x20), 56 (0x38)
	 */
	0x20, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00 };

uint8_t fsrefs_test_ministore_node_key_before[ 4 ] = { 0x00, 0x00, 0x00, 0x00 };
uint8_t fsrefs_test_ministore_node_key_match[ 4 ]  = { 0x00, 0x02, 0x00, 0x00 };
uint8_t fsrefs_test_ministore_node_key_after[ 4 ]  = { 0x00, 0x03, 0x00, 0x00 };

/* Tests the libfsrefs_ministore_node_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_ministore_node_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libfsrefs_ministore_node_t *ministore_node = NULL;
	int result                                 = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 2;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases
	 */
	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "ministore_node",
	 ministore_node );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_ministore_node_free(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "ministore_node",
	 ministore_node );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_ministore_node_initialize(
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

	ministore_node = (libfsrefs_ministore_node_t *) 0x12345678UL;

	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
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

	ministore_node = NULL;

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_ministore_node_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_ministore_node_initialize(
		          &ministore_node,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( ministore_node != NULL )
			{
				libfsrefs_ministore_node_free(
				 &ministore_node,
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
			 "ministore_node",
			 ministore_node );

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
		/* Test libfsrefs_ministore_node_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_ministore_node_initialize(
		          &ministore_node,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( ministore_node != NULL )
			{
				libfsrefs_ministore_node_free(
				 &ministore_node,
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
			 "ministore_node",
			 ministore_node );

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
	if( ministore_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &ministore_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_ministore_node_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_ministore_node_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsrefs_ministore_node_free(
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

/* Tests the libfsrefs_ministore_node_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_ministore_node_read_data(
     void )
{
	uint8_t test_data[ 136 ];

	libcerror_error_t *error                   = NULL;
	libfsrefs_io_handle_t *io_handle           = NULL;
	libfsrefs_ministore_node_t *ministore_node = NULL;
	int result                                 = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 12;
	int test_number                            = 0;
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->major_format_version = 1;

	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "ministore_node",
	 ministore_node );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular v1 case
	 */
	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          fsrefs_test_ministore_node_data1,
	          136,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "ministore_node->header_data_size",
	 ministore_node->header_data_size,
	 (size_t) 8 );

	FSREFS_TEST_ASSERT_EQUAL_UINT8(
	 "ministore_node->node_type_flags",
	 ministore_node->node_type_flags,
	 0x02 );

	/* Test data already set error case
	 */
	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          fsrefs_test_ministore_node_data1,
	          136,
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

	result = libfsrefs_ministore_node_free(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "ministore_node",
	 ministore_node );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular v3 case with upper 16-bit flags on record offsets
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 130 ] = 0x01;
	test_data[ 134 ] = 0x02;

	io_handle->major_format_version = 3;

	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_ministore_node_free(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	io_handle->major_format_version = 1;

	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_read_data(
	          NULL,
	          io_handle,
	          fsrefs_test_ministore_node_data1,
	          136,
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

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          NULL,
	          fsrefs_test_ministore_node_data1,
	          136,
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

	io_handle->major_format_version = 99;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          fsrefs_test_ministore_node_data1,
	          136,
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

	io_handle->major_format_version = 1;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          NULL,
	          136,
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

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          fsrefs_test_ministore_node_data1,
	          2,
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

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          fsrefs_test_ministore_node_data1,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test invalid node_header_offset (< 4)
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 0 ] = 0x02;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid data_area_start_offset
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 48 ] = 0x04;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid data_area_end_offset
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 52 ] = 0xff;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid record_offsets_start_offset
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 64 ] = 0x04;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid number_of_record_offsets
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 68 ] = 0x10;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid record_offsets_end_offset
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 72 ] = 0xff;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid record_data_offset
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 128 ] = 0x10;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid record_data_size (too large)
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 80 ] = 0xff;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid node record (key_data_offset out of bounds)
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 84 ] = 0x04;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	/* Test invalid tree header data (node_header_offset = 12, data_size = 24)
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	test_data[ 0 ] = 12;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          24,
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

	/* Test invalid node header data (node_header_offset = 4, data_size = 24)
	 */
	test_data[ 0 ] = 4;

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          24,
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

	/* Test record_data_offset with fewer than 4 bytes remaining in buffer
	 */
	if( memory_copy(
	     test_data,
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 52 ] ),
	 88 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 68 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 72 ] ),
	 84 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 128 ] ),
	 86 );

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          test_data,
	          136,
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

	result = libfsrefs_ministore_node_free(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libfsrefs_ministore_node_initialize(
		          &ministore_node,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_ministore_node_read_data(
		          ministore_node,
		          io_handle,
		          fsrefs_test_ministore_node_data1,
		          136,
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
		result = libfsrefs_ministore_node_free(
		          &ministore_node,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	/* Clean up
	 */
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
	if( ministore_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &ministore_node,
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

/* Tests the libfsrefs_ministore_node_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_ministore_node_read_file_io_handle(
     void )
{
	uint8_t block_data[ 16384 ];

	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfsrefs_block_reference_t *block_reference = NULL;
	libfsrefs_io_handle_t *io_handle             = NULL;
	libfsrefs_ministore_node_t *ministore_node   = NULL;
	int result                                   = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 3;
	int test_number                              = 0;
#endif

	/* Initialize test
	 */
	if( memory_set(
	     block_data,
	     0,
	     16384 ) == NULL )
	{
		goto on_error;
	}
	/* Prepare v1 metadata block: 48-byte header + ministore node data
	 */
	if( memory_copy(
	     &( block_data[ 48 ] ),
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	result = libfsrefs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->major_format_version = 1;
	io_handle->metadata_block_size  = 16384;

	result = libfsrefs_block_reference_initialize(
	          &block_reference,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	block_reference->block_numbers[ 0 ] = 1;
	block_reference->block_offsets[ 0 ] = 0;

	result = fsrefs_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          16384,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular v1 case
	 */
	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
	          block_reference,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test internal_data already set
	 */
	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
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

	result = libfsrefs_ministore_node_free(
	          &ministore_node,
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

	/* Test regular v3 case with 4096-byte metadata block size and "MSB+" signature
	 */
	if( memory_set(
	     block_data,
	     0,
	     16384 ) == NULL )
	{
		goto on_error;
	}
	block_data[ 0 ] = 'M';
	block_data[ 1 ] = 'S';
	block_data[ 2 ] = 'B';
	block_data[ 3 ] = '+';

	if( memory_copy(
	     &( block_data[ 80 ] ),
	     fsrefs_test_ministore_node_data1,
	     136 ) == NULL )
	{
		goto on_error;
	}
	io_handle->major_format_version = 3;
	io_handle->metadata_block_size  = 4096;

	result = fsrefs_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          16384,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
	          block_reference,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_ministore_node_free(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test v3 invalid signature error case
	 */
	block_data[ 0 ] = 'X';

	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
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

	/* Test error cases
	 */
	result = libfsrefs_ministore_node_read_file_io_handle(
	          NULL,
	          io_handle,
	          file_io_handle,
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

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          NULL,
	          file_io_handle,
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

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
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

	io_handle->major_format_version = 99;

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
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

	io_handle->major_format_version = 3;
	io_handle->metadata_block_size  = 16;

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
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

	io_handle->metadata_block_size = 4096;

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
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

#if defined( HAVE_FSREFS_TEST_MEMORY )

	/* Restore valid v3 signature for memory fault injection tests
	 */
	block_data[ 0 ] = 'M';

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_ministore_node_read_file_io_handle with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_ministore_node_read_file_io_handle(
		          ministore_node,
		          io_handle,
		          file_io_handle,
		          block_reference,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			result = libfsrefs_ministore_node_free(
			          &ministore_node,
			          &error );

			FSREFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libfsrefs_ministore_node_initialize(
			          &ministore_node,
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
#if defined( OPTIMIZATION_DISABLED )

	/* Test libfsrefs_ministore_node_read_file_io_handle with memset failing
	 */
	fsrefs_test_memset_attempts_before_fail = 0;

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
	          block_reference,
	          &error );

	if( fsrefs_test_memset_attempts_before_fail != -1 )
	{
		fsrefs_test_memset_attempts_before_fail = -1;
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
#if defined( HAVE_NO_BUILTIN_MEMCPY )

	/* Test libfsrefs_ministore_node_read_file_io_handle with memcpy failing
	 */
	fsrefs_test_memcpy_attempts_before_fail = 0;

	result = libfsrefs_ministore_node_read_file_io_handle(
	          ministore_node,
	          io_handle,
	          file_io_handle,
	          block_reference,
	          &error );

	if( fsrefs_test_memcpy_attempts_before_fail != -1 )
	{
		fsrefs_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_NO_BUILTIN_MEMCPY ) */
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsrefs_ministore_node_free(
	          &ministore_node,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( ministore_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &ministore_node,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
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
	return( 0 );
}

/* Tests the libfsrefs_ministore_node_get_number_of_records function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_ministore_node_get_number_of_records(
     libfsrefs_ministore_node_t *ministore_node )
{
	libcerror_error_t *error                 = NULL;
	libfsrefs_ministore_node_t *empty_node   = NULL;
	int number_of_records                    = 0;
	int result                               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_ministore_node_get_number_of_records(
	          ministore_node,
	          &number_of_records,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_records",
	 number_of_records,
	 2 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_ministore_node_get_number_of_records(
	          NULL,
	          &number_of_records,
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

	result = libfsrefs_ministore_node_get_number_of_records(
	          ministore_node,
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

	result = libfsrefs_ministore_node_initialize(
	          &empty_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_get_number_of_records(
	          empty_node,
	          &number_of_records,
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

	result = libfsrefs_ministore_node_free(
	          &empty_node,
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
	if( empty_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &empty_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_ministore_node_get_record_by_index function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_ministore_node_get_record_by_index(
     libfsrefs_ministore_node_t *ministore_node )
{
	libcerror_error_t *error               = NULL;
	libfsrefs_ministore_node_t *empty_node = NULL;
	libfsrefs_node_record_t *node_record   = NULL;
	int result                             = 0;

	/* Test regular cases
	 */
	result = libfsrefs_ministore_node_get_record_by_index(
	          ministore_node,
	          0,
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_record",
	 node_record );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_ministore_node_get_record_by_index(
	          NULL,
	          0,
	          &node_record,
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

	result = libfsrefs_ministore_node_get_record_by_index(
	          ministore_node,
	          -1,
	          &node_record,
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

	result = libfsrefs_ministore_node_get_record_by_index(
	          ministore_node,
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

	result = libfsrefs_ministore_node_initialize(
	          &empty_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_get_record_by_index(
	          empty_node,
	          0,
	          &node_record,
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

	result = libfsrefs_ministore_node_free(
	          &empty_node,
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
	if( empty_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &empty_node,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_ministore_node_get_record_by_key function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_ministore_node_get_record_by_key(
     libfsrefs_ministore_node_t *ministore_node )
{
	libcerror_error_t *error               = NULL;
	libfsrefs_ministore_node_t *empty_node = NULL;
	libfsrefs_node_record_t *node_record   = NULL;
	const uint8_t *saved_key_data          = NULL;
	int result                             = 0;

	/* Test regular cases (match)
	 */
	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          fsrefs_test_ministore_node_key_match,
	          4,
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "node_record",
	 node_record );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test not found (key smaller than first record)
	 */
	node_record = NULL;

	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          fsrefs_test_ministore_node_key_before,
	          4,
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "node_record",
	 node_record );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test not found (key greater than all records)
	 */
	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          fsrefs_test_ministore_node_key_after,
	          4,
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_ministore_node_get_record_by_key(
	          NULL,
	          fsrefs_test_ministore_node_key_match,
	          4,
	          &node_record,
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

	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          NULL,
	          4,
	          &node_record,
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

	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          fsrefs_test_ministore_node_key_match,
	          0,
	          &node_record,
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

	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          fsrefs_test_ministore_node_key_match,
	          (size_t) SSIZE_MAX + 1,
	          &node_record,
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

	/* Test key size mismatch
	 */
	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          fsrefs_test_ministore_node_key_match,
	          2,
	          &node_record,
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

	/* Test record with missing key_data
	 */
	result = libfsrefs_ministore_node_get_record_by_index(
	          ministore_node,
	          0,
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	saved_key_data        = node_record->key_data;
	node_record->key_data = NULL;

	result = libfsrefs_ministore_node_get_record_by_key(
	          ministore_node,
	          fsrefs_test_ministore_node_key_match,
	          4,
	          &node_record,
	          &error );

	/* Restore key_data before assertions so cleanup stays consistent
	 */
	libfsrefs_ministore_node_get_record_by_index(
	 ministore_node,
	 0,
	 &node_record,
	 NULL );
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

	/* Test missing data on empty node
	 */
	result = libfsrefs_ministore_node_initialize(
	          &empty_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_get_record_by_key(
	          empty_node,
	          fsrefs_test_ministore_node_key_match,
	          4,
	          &node_record,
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

	result = libfsrefs_ministore_node_free(
	          &empty_node,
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
	if( empty_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &empty_node,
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
#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )
	libcerror_error_t *error                   = NULL;
	libfsrefs_io_handle_t *io_handle           = NULL;
	libfsrefs_ministore_node_t *ministore_node = NULL;
	int result                                 = 0;
#endif

	FSREFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSREFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

	FSREFS_TEST_RUN(
	 "libfsrefs_ministore_node_initialize",
	 fsrefs_test_ministore_node_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_ministore_node_free",
	 fsrefs_test_ministore_node_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_ministore_node_read_data",
	 fsrefs_test_ministore_node_read_data );

	FSREFS_TEST_RUN(
	 "libfsrefs_ministore_node_read_file_io_handle",
	 fsrefs_test_ministore_node_read_file_io_handle );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize ministore node for getter tests
	 */
	result = libfsrefs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->major_format_version = 1;

	result = libfsrefs_ministore_node_initialize(
	          &ministore_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_ministore_node_read_data(
	          ministore_node,
	          io_handle,
	          fsrefs_test_ministore_node_data1,
	          136,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_ministore_node_get_number_of_records",
	 fsrefs_test_ministore_node_get_number_of_records,
	 ministore_node );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_ministore_node_get_record_by_index",
	 fsrefs_test_ministore_node_get_record_by_index,
	 ministore_node );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_ministore_node_get_record_by_key",
	 fsrefs_test_ministore_node_get_record_by_key,
	 ministore_node );

	/* Clean up
	 */
	result = libfsrefs_ministore_node_free(
	          &ministore_node,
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

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( ministore_node != NULL )
	{
		libfsrefs_ministore_node_free(
		 &ministore_node,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsrefs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */
}
