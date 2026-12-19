/*
 * Library attribute_values type test program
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

#include "fsrefs_test_libcerror.h"
#include "fsrefs_test_libfsrefs.h"
#include "fsrefs_test_macros.h"
#include "fsrefs_test_memory.h"
#include "fsrefs_test_unused.h"

#include "../libfsrefs/libfsrefs_attribute_values.h"
#include "../libfsrefs/libfsrefs_io_handle.h"
#include "../libfsrefs/libfsrefs_node_record.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

uint8_t fsrefs_test_attribute_values_key_data[ 22 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x80, 0x00, 0x00, 0x00,
	'$', 0x00, 'D', 0x00, 'A', 0x00, 'T', 0x00, 'A', 0x00 };

/* Helper to build a valid non-resident attribute ministore node buffer (232 bytes):
 * - 4 bytes node_header_offset = 136 (4 + 36 tree header + 96 fsrefs_attribute_non_resident_t)
 * - 36 bytes tree header
 * - 96 bytes fsrefs_attribute_non_resident_t
 * - 32 bytes node header at offset 136 (data_area_start=32, data_area_end=88, flags=0x02,
 *   record_offsets_start=88, number_of_record_offsets=1, record_offsets_end=92)
 * - 56 bytes record 0 at node offset 32 (data offset 168):
 *   16-byte header + 8-byte key + 32-byte fsrefs_data_run_t value
 * - 4 bytes record offset entry at node offset 88 (data offset 224) = 32
 */
static int fsrefs_test_attribute_values_build_non_resident_data(
            uint8_t *buffer,
            size_t buffer_size )
{
	if( ( buffer == NULL )
	 || ( buffer_size < 232 ) )
	{
		return( -1 );
	}
	if( memory_set(
	     buffer,
	     0,
	     232 ) == NULL )
	{
		return( -1 );
	}
	/* Set node_header_offset = 136
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 136 );

	/* Set tree header table_data_offset = 36
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 4 ] ),
	 36 );

	/* Set non-resident attribute sizes (allocated=16384, data=100, valid=100)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 + 12 ] ),
	 (uint64_t) 16384 );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 + 20 ] ),
	 (uint64_t) 100 );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 + 28 ] ),
	 (uint64_t) 100 );

	/* Set node header at offset 136
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 136 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 136 + 4 ] ),
	 88 );
	buffer[ 136 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 136 + 16 ] ),
	 88 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 136 + 20 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 136 + 24 ] ),
	 92 );

	/* Set record 0 at offset 168 (node offset 32)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 168 + 0 ] ),
	 56 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 168 + 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 168 + 6 ] ),
	 8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 168 + 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 168 + 12 ] ),
	 32 );

	/* Set data_run at offset 192
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 192 + 0 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 192 + 8 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 192 + 16 ] ),
	 (uint64_t) 10 );

	/* Set record offset entry at offset 224
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 224 ] ),
	 32 );

	return( 1 );
}

/* Tests the libfsrefs_attribute_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_initialize(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsrefs_attribute_values_t *attribute_values = NULL;
	int result                                     = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 2;
	int number_of_memset_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Test regular cases
	 */
	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_initialize(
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

	attribute_values = (libfsrefs_attribute_values_t *) 0x12345678UL;

	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	attribute_values = NULL;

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
		/* Test libfsrefs_attribute_values_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_attribute_values_initialize(
		          &attribute_values,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( attribute_values != NULL )
			{
				libfsrefs_attribute_values_free(
				 &attribute_values,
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
			 "attribute_values",
			 attribute_values );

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
		/* Test libfsrefs_attribute_values_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_attribute_values_initialize(
		          &attribute_values,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( attribute_values != NULL )
			{
				libfsrefs_attribute_values_free(
				 &attribute_values,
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
			 "attribute_values",
			 attribute_values );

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
	if( attribute_values != NULL )
	{
		libfsrefs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_attribute_values_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_free(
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

/* Tests the libfsrefs_attribute_values_read_non_resident function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_read_non_resident(
     void )
{
	uint8_t test_data[ 232 ];

	libcerror_error_t *error                       = NULL;
	libfsrefs_attribute_values_t *attribute_values = NULL;
	libfsrefs_io_handle_t *io_handle               = NULL;
	int result                                     = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 12;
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

	io_handle->major_format_version = 1;
	io_handle->cluster_block_size   = 16384;

	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsrefs_test_attribute_values_build_non_resident_data(
	          test_data,
	          232 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libfsrefs_attribute_values_read_non_resident(
	          attribute_values,
	          io_handle,
	          test_data,
	          232,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_read_non_resident(
	          NULL,
	          io_handle,
	          test_data,
	          232,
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

	result = libfsrefs_attribute_values_read_non_resident(
	          attribute_values,
	          io_handle,
	          NULL,
	          232,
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

	/* Test unsupported node type flags
	 */
	test_data[ 136 + 13 ] = 0x01;

	result = libfsrefs_attribute_values_read_non_resident(
	          attribute_values,
	          io_handle,
	          test_data,
	          232,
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

	/* Test missing header data (node_header_offset = 4)
	 */
	if( memory_set(
	     test_data,
	     0,
	     232 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 0 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 4 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 4 + 4 ] ),
	 32 );
	test_data[ 4 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 4 + 16 ] ),
	 32 );

	result = libfsrefs_attribute_values_read_non_resident(
	          attribute_values,
	          io_handle,
	          test_data,
	          64,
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

	/* Test header data size mismatch (node_header_offset = 48 -> header_data_size = 8 != 96)
	 */
	if( memory_set(
	     test_data,
	     0,
	     232 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 0 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 48 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 48 + 4 ] ),
	 32 );
	test_data[ 48 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 48 + 16 ] ),
	 32 );

	result = libfsrefs_attribute_values_read_non_resident(
	          attribute_values,
	          io_handle,
	          test_data,
	          100,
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

	/* Test invalid data run value (value_data_size < 32)
	 */
	result = fsrefs_test_attribute_values_build_non_resident_data(
	          test_data,
	          232 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 &( test_data[ 168 + 12 ] ),
	 4 );

	result = libfsrefs_attribute_values_read_non_resident(
	          attribute_values,
	          io_handle,
	          test_data,
	          232,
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

	result = fsrefs_test_attribute_values_build_non_resident_data(
	          test_data,
	          232 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_attribute_values_read_non_resident with malloc failing
		 */
		result = libfsrefs_attribute_values_free(
		          &attribute_values,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsrefs_attribute_values_initialize(
		          &attribute_values,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_attribute_values_read_non_resident(
		          attribute_values,
		          io_handle,
		          test_data,
		          232,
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
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsrefs_attribute_values_free(
	          &attribute_values,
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
	if( attribute_values != NULL )
	{
		libfsrefs_attribute_values_free(
		 &attribute_values,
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

/* Tests the libfsrefs_attribute_values_read_resident function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_read_resident(
     void )
{
	uint8_t test_data[ 80 ];

	libcerror_error_t *error                       = NULL;
	libfsrefs_attribute_values_t *attribute_values = NULL;
	int result                                     = 0;

	/* Initialize test
	 */
	if( memory_set(
	     test_data,
	     0,
	     80 ) == NULL )
	{
		goto on_error;
	}
	/* Set inline_data_offset = 60, inline_data_size = 12
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 4 ] ),
	 60 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 8 ] ),
	 12 );

	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libfsrefs_attribute_values_read_resident(
	          attribute_values,
	          test_data,
	          80,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_read_resident(
	          NULL,
	          test_data,
	          80,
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

	result = libfsrefs_attribute_values_read_resident(
	          attribute_values,
	          NULL,
	          80,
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

	result = libfsrefs_attribute_values_read_resident(
	          attribute_values,
	          test_data,
	          10,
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

	result = libfsrefs_attribute_values_read_resident(
	          attribute_values,
	          test_data,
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

	/* Test inline_data_offset out of bounds (< 60)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 4 ] ),
	 16 );

	result = libfsrefs_attribute_values_read_resident(
	          attribute_values,
	          test_data,
	          80,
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

	/* Test inline_data_size out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 4 ] ),
	 60 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 8 ] ),
	 100 );

	result = libfsrefs_attribute_values_read_resident(
	          attribute_values,
	          test_data,
	          80,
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
	result = libfsrefs_attribute_values_free(
	          &attribute_values,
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
	if( attribute_values != NULL )
	{
		libfsrefs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_attribute_values_read_node_record function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_read_node_record(
     void )
{
	uint8_t non_resident_data[ 232 ];
	uint8_t resident_data[ 80 ];

	libcerror_error_t *error                       = NULL;
	libfsrefs_attribute_values_t *attribute_values = NULL;
	libfsrefs_io_handle_t *io_handle               = NULL;
	libfsrefs_node_record_t *node_record           = NULL;
	int result                                     = 0;

	/* Initialize test
	 */
	if( memory_set(
	     resident_data,
	     0,
	     80 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( resident_data[ 4 ] ),
	 60 );
	byte_stream_copy_from_uint32_little_endian(
	 &( resident_data[ 8 ] ),
	 12 );

	result = fsrefs_test_attribute_values_build_non_resident_data(
	          non_resident_data,
	          232 );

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
	io_handle->cluster_block_size   = 16384;

	result = libfsrefs_node_record_initialize(
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	node_record->key_data        = fsrefs_test_attribute_values_key_data;
	node_record->key_data_size   = 22;
	node_record->flags           = 0;
	node_record->value_data      = resident_data;
	node_record->value_data_size = 80;

	/* Test regular resident case
	 */
	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT32(
	 "attribute_values->attribute_type",
	 attribute_values->attribute_type,
	 (uint32_t) 0x00000080UL );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test name_data already set error case
	 */
	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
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

	result = libfsrefs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular non-resident case
	 */
	node_record->flags           = 0x0008;
	node_record->value_data      = non_resident_data;
	node_record->value_data_size = 232;

	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_attribute_values_read_node_record(
	          NULL,
	          io_handle,
	          node_record,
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

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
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

	node_record->key_data = NULL;

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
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

	node_record->key_data      = fsrefs_test_attribute_values_key_data;
	node_record->key_data_size = 10;

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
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

	/* Test failing non-resident and resident value reads
	 */
	node_record->key_data_size   = 22;
	node_record->flags           = 0x0008;
	node_record->value_data      = NULL;
	node_record->value_data_size = 0;

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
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

	node_record->flags = 0;

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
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

	/* Test libfsrefs_attribute_values_read_node_record with malloc failing
	 */
	node_record->flags           = 0;
	node_record->value_data      = resident_data;
	node_record->value_data_size = 80;

	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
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
#if defined( OPTIMIZATION_DISABLED ) && defined( HAVE_NO_BUILTIN_MEMCPY )

	/* Test libfsrefs_attribute_values_read_node_record with memcpy failing
	 */
	fsrefs_test_memcpy_attempts_before_fail = 0;

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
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
#endif /* defined( OPTIMIZATION_DISABLED ) && defined( HAVE_NO_BUILTIN_MEMCPY ) */
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsrefs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_node_record_free(
	          &node_record,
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
	if( attribute_values != NULL )
	{
		libfsrefs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	if( node_record != NULL )
	{
		libfsrefs_node_record_free(
		 &node_record,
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

/* Tests the libfsrefs_attribute_values_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_get_utf8_name_size(
     libfsrefs_attribute_values_t *attribute_values )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_attribute_values_get_utf8_name_size(
	          attribute_values,
	          &utf8_string_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 6 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libfsrefs_attribute_values_get_utf8_name_size(
	          attribute_values,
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

/* Tests the libfsrefs_attribute_values_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_get_utf8_name(
     libfsrefs_attribute_values_t *attribute_values )
{
	uint8_t utf8_string[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_attribute_values_get_utf8_name(
	          attribute_values,
	          utf8_string,
	          16,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          "$DATA",
	          6 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_get_utf8_name(
	          NULL,
	          utf8_string,
	          16,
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

	result = libfsrefs_attribute_values_get_utf8_name(
	          attribute_values,
	          NULL,
	          16,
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

	result = libfsrefs_attribute_values_get_utf8_name(
	          attribute_values,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_attribute_values_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_get_utf16_name_size(
     libfsrefs_attribute_values_t *attribute_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_attribute_values_get_utf16_name_size(
	          attribute_values,
	          &utf16_string_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 6 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libfsrefs_attribute_values_get_utf16_name_size(
	          attribute_values,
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

/* Tests the libfsrefs_attribute_values_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_attribute_values_get_utf16_name(
     libfsrefs_attribute_values_t *attribute_values )
{
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_attribute_values_get_utf16_name(
	          attribute_values,
	          utf16_string,
	          16,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSREFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) '$' );

	FSREFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 5 ]",
	 utf16_string[ 5 ],
	 0 );

	/* Test error cases
	 */
	result = libfsrefs_attribute_values_get_utf16_name(
	          NULL,
	          utf16_string,
	          16,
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

	result = libfsrefs_attribute_values_get_utf16_name(
	          attribute_values,
	          NULL,
	          16,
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

	result = libfsrefs_attribute_values_get_utf16_name(
	          attribute_values,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	uint8_t resident_data[ 80 ];

	libcerror_error_t *error                       = NULL;
	libfsrefs_attribute_values_t *attribute_values = NULL;
	libfsrefs_io_handle_t *io_handle               = NULL;
	libfsrefs_node_record_t *node_record           = NULL;
	int result                                     = 0;
#endif

	FSREFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSREFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

	FSREFS_TEST_RUN(
	 "libfsrefs_attribute_values_initialize",
	 fsrefs_test_attribute_values_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_attribute_values_free",
	 fsrefs_test_attribute_values_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_attribute_values_read_non_resident",
	 fsrefs_test_attribute_values_read_non_resident );

	FSREFS_TEST_RUN(
	 "libfsrefs_attribute_values_read_resident",
	 fsrefs_test_attribute_values_read_resident );

	FSREFS_TEST_RUN(
	 "libfsrefs_attribute_values_read_node_record",
	 fsrefs_test_attribute_values_read_node_record );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize attribute values for getter tests
	 */
	if( memory_set(
	     resident_data,
	     0,
	     80 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( resident_data[ 4 ] ),
	 60 );
	byte_stream_copy_from_uint32_little_endian(
	 &( resident_data[ 8 ] ),
	 12 );

	result = libfsrefs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->major_format_version = 1;

	result = libfsrefs_node_record_initialize(
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	node_record->key_data        = fsrefs_test_attribute_values_key_data;
	node_record->key_data_size   = 22;
	node_record->flags           = 0;
	node_record->value_data      = resident_data;
	node_record->value_data_size = 80;

	result = libfsrefs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_attribute_values_read_node_record(
	          attribute_values,
	          io_handle,
	          node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_attribute_values_get_utf8_name_size",
	 fsrefs_test_attribute_values_get_utf8_name_size,
	 attribute_values );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_attribute_values_get_utf8_name",
	 fsrefs_test_attribute_values_get_utf8_name,
	 attribute_values );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_attribute_values_get_utf16_name_size",
	 fsrefs_test_attribute_values_get_utf16_name_size,
	 attribute_values );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_attribute_values_get_utf16_name",
	 fsrefs_test_attribute_values_get_utf16_name,
	 attribute_values );

	/* Clean up
	 */
	result = libfsrefs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_node_record_free(
	          &node_record,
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
	if( attribute_values != NULL )
	{
		libfsrefs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	if( node_record != NULL )
	{
		libfsrefs_node_record_free(
		 &node_record,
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
