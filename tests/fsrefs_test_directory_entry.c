/*
 * Library directory_entry type test program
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

#include "../libfsrefs/libfsrefs_directory_entry.h"
#include "../libfsrefs/libfsrefs_io_handle.h"
#include "../libfsrefs/libfsrefs_node_record.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

uint8_t fsrefs_test_directory_entry_attr_key[ 22 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x80, 0x00, 0x00, 0x00,
	'$', 0x00, 'D', 0x00, 'A', 0x00, 'T', 0x00, 'A', 0x00 };

uint8_t fsrefs_test_directory_entry_dir_key[ 12 ] = {
	0x30, 0x00, 0x02, 0x00,
	't', 0x00, 'e', 0x00, 's', 0x00, 't', 0x00 };

uint8_t fsrefs_test_directory_entry_file_key[ 12 ] = {
	0x30, 0x00, 0x01, 0x00,
	'f', 0x00, 'i', 0x00, 'l', 0x00, 'e', 0x00 };

/* Helper to build a valid file values ministore node buffer (324 bytes):
 * - 4 bytes node_header_offset = 168 (4 + 36 tree header + 128 fsrefs_file_values_t)
 * - 36 bytes tree header
 * - 128 bytes fsrefs_file_values_t
 * - 32 bytes node header at offset 168 (data_area_start=32, data_area_end=152, flags=0x02,
 *   record_offsets_start=152, number_of_record_offsets=1, record_offsets_end=156)
 * - 120 bytes record 0 at node offset 32 (data offset 200):
 *   16-byte header + 24-byte key (22 bytes "$DATA" attr key) + 80-byte resident attr
 * - 4 bytes record offset entry at node offset 152 (data offset 320) = 32
 */
static int fsrefs_test_directory_entry_build_file_values_data(
            uint8_t *buffer,
            size_t buffer_size )
{
	if( ( buffer == NULL )
	 || ( buffer_size < 324 ) )
	{
		return( -1 );
	}
	if( memory_set(
	     buffer,
	     0,
	     324 ) == NULL )
	{
		return( -1 );
	}
	/* Set node_header_offset = 168
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 168 );

	/* Set tree header
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 4 ] ),
	 36 );

	/* Set file values timestamps and attribute flags at offset 40
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 + 0 ] ),
	 0x01d0000000000001ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 + 8 ] ),
	 0x01d0000000000002ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 + 16 ] ),
	 0x01d0000000000003ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 + 24 ] ),
	 0x01d0000000000004ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 40 + 32 ] ),
	 0x00000020UL );

	/* Set node header at offset 168
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 168 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 168 + 4 ] ),
	 152 );
	buffer[ 168 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 168 + 16 ] ),
	 152 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 168 + 20 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 168 + 24 ] ),
	 156 );

	/* Set record 0 at offset 200 (node offset 32)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 200 + 0 ] ),
	 120 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 200 + 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 200 + 6 ] ),
	 22 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 200 + 10 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 200 + 12 ] ),
	 80 );
	if( memory_copy(
	     &( buffer[ 200 + 16 ] ),
	     fsrefs_test_directory_entry_attr_key,
	     22 ) == NULL )
	{
		return( -1 );
	}
	/* Set resident attribute value at offset 240
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 240 + 4 ] ),
	 60 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 240 + 8 ] ),
	 8 );

	/* Set record offset entry at offset 320
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 320 ] ),
	 32 );

	return( 1 );
}

/* Helper to build a valid 72-byte directory values buffer
 */
static int fsrefs_test_directory_entry_build_directory_values_data(
            uint8_t *buffer,
            size_t buffer_size )
{
	if( ( buffer == NULL )
	 || ( buffer_size < 72 ) )
	{
		return( -1 );
	}
	if( memory_set(
	     buffer,
	     0,
	     72 ) == NULL )
	{
		return( -1 );
	}
	/* Set object_identifier = 0x00000701
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 0 ] ),
	 0x00000701ULL );

	/* Set creation, modification, entry modification, and access times
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 16 ] ),
	 0x01d0000000000010ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 24 ] ),
	 0x01d0000000000020ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 32 ] ),
	 0x01d0000000000030ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 ] ),
	 0x01d0000000000040ULL );

	/* Set file_attribute_flags = 0x00000010 (directory)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 64 ] ),
	 0x00000010UL );

	return( 1 );
}

/* Tests the libfsrefs_directory_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_initialize(
     void )
{
	libcerror_error_t *error                     = NULL;
	libfsrefs_directory_entry_t *directory_entry = NULL;
	int result                                   = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 2;
	int number_of_memset_fail_tests              = 1;
	int test_number                              = 0;
#endif

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_initialize(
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

	result = libfsrefs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_initialize(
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

	directory_entry = (libfsrefs_directory_entry_t *) 0x12345678UL;

	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	directory_entry = NULL;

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
		/* Test libfsrefs_directory_entry_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libfsrefs_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
		/* Test libfsrefs_directory_entry_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libfsrefs_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
	if( directory_entry != NULL )
	{
		libfsrefs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_directory_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_free(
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

/* Tests the libfsrefs_directory_entry_read_directory_values function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_read_directory_values(
     void )
{
	uint8_t test_data[ 72 ];

	libcerror_error_t *error                     = NULL;
	libfsrefs_directory_entry_t *directory_entry = NULL;
	int result                                   = 0;

	/* Initialize test
	 */
	result = fsrefs_test_directory_entry_build_directory_values_data(
	          test_data,
	          72 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libfsrefs_directory_entry_read_directory_values(
	          directory_entry,
	          test_data,
	          72,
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
	result = libfsrefs_directory_entry_read_directory_values(
	          NULL,
	          test_data,
	          72,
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

	result = libfsrefs_directory_entry_read_directory_values(
	          directory_entry,
	          NULL,
	          72,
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

	result = libfsrefs_directory_entry_read_directory_values(
	          directory_entry,
	          test_data,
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

	/* Clean up
	 */
	result = libfsrefs_directory_entry_free(
	          &directory_entry,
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
	if( directory_entry != NULL )
	{
		libfsrefs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_directory_entry_read_file_values function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_read_file_values(
     void )
{
	uint8_t test_data[ 324 ];

	libcerror_error_t *error                     = NULL;
	libfsrefs_directory_entry_t *directory_entry = NULL;
	libfsrefs_io_handle_t *io_handle             = NULL;
	int result                                   = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 14;
	int test_number                              = 0;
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

	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsrefs_test_directory_entry_build_file_values_data(
	          test_data,
	          324 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libfsrefs_directory_entry_read_file_values(
	          directory_entry,
	          io_handle,
	          test_data,
	          324,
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
	result = libfsrefs_directory_entry_read_file_values(
	          NULL,
	          io_handle,
	          test_data,
	          324,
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

	result = libfsrefs_directory_entry_read_file_values(
	          directory_entry,
	          io_handle,
	          NULL,
	          324,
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
	test_data[ 168 + 13 ] = 0x01;

	result = libfsrefs_directory_entry_read_file_values(
	          directory_entry,
	          io_handle,
	          test_data,
	          324,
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

	/* Test 0 attribute records
	 */
	test_data[ 168 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 168 + 20 ] ),
	 0 );

	result = libfsrefs_directory_entry_read_file_values(
	          directory_entry,
	          io_handle,
	          test_data,
	          324,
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
	     324 ) == NULL )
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

	result = libfsrefs_directory_entry_read_file_values(
	          directory_entry,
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

	/* Test header data size mismatch
	 */
	if( memory_set(
	     test_data,
	     0,
	     324 ) == NULL )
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

	result = libfsrefs_directory_entry_read_file_values(
	          directory_entry,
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

	/* Test invalid attribute record inside file values
	 */
	result = fsrefs_test_directory_entry_build_file_values_data(
	          test_data,
	          324 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 &( test_data[ 200 + 6 ] ),
	 4 );

	result = libfsrefs_directory_entry_read_file_values(
	          directory_entry,
	          io_handle,
	          test_data,
	          324,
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

	result = fsrefs_test_directory_entry_build_file_values_data(
	          test_data,
	          324 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_directory_entry_read_file_values with malloc failing
		 */
		result = libfsrefs_directory_entry_free(
		          &directory_entry,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsrefs_directory_entry_initialize(
		          &directory_entry,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_directory_entry_read_file_values(
		          directory_entry,
		          io_handle,
		          test_data,
		          324,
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
	result = libfsrefs_directory_entry_free(
	          &directory_entry,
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
	if( directory_entry != NULL )
	{
		libfsrefs_directory_entry_free(
		 &directory_entry,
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

/* Tests the libfsrefs_directory_entry_read_node_record function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_read_node_record(
     void )
{
	uint8_t dir_values[ 72 ];
	uint8_t file_values[ 324 ];

	libcerror_error_t *error                     = NULL;
	libfsrefs_directory_entry_t *directory_entry = NULL;
	libfsrefs_io_handle_t *io_handle             = NULL;
	libfsrefs_node_record_t *node_record         = NULL;
	int result                                   = 0;

	/* Initialize test
	 */
	result = fsrefs_test_directory_entry_build_directory_values_data(
	          dir_values,
	          72 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsrefs_test_directory_entry_build_file_values_data(
	          file_values,
	          324 );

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

	result = libfsrefs_node_record_initialize(
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test directory entry (entry_type == 2)
	 */
	node_record->key_data        = fsrefs_test_directory_entry_dir_key;
	node_record->key_data_size   = 12;
	node_record->value_data      = dir_values;
	node_record->value_data_size = 72;

	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	/* Test name_data already set error case
	 */
	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	result = libfsrefs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file entry (entry_type == 1)
	 */
	node_record->key_data        = fsrefs_test_directory_entry_file_key;
	node_record->key_data_size   = 12;
	node_record->value_data      = file_values;
	node_record->value_data_size = 324;

	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	result = libfsrefs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_entry_read_node_record(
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

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	node_record->key_data      = fsrefs_test_directory_entry_dir_key;
	node_record->key_data_size = 4;

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	/* Test failing directory values and file values reads
	 */
	node_record->key_data        = fsrefs_test_directory_entry_dir_key;
	node_record->key_data_size   = 12;
	node_record->value_data      = NULL;
	node_record->value_data_size = 0;

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	node_record->key_data = fsrefs_test_directory_entry_file_key;

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	/* Test libfsrefs_directory_entry_read_node_record with malloc failing
	 */
	node_record->key_data        = fsrefs_test_directory_entry_dir_key;
	node_record->key_data_size   = 12;
	node_record->value_data      = dir_values;
	node_record->value_data_size = 72;

	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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

	/* Test libfsrefs_directory_entry_read_node_record with memcpy failing
	 */
	fsrefs_test_memcpy_attempts_before_fail = 0;

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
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
	result = libfsrefs_directory_entry_free(
	          &directory_entry,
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
	if( directory_entry != NULL )
	{
		libfsrefs_directory_entry_free(
		 &directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_object_identifier function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_object_identifier(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error   = NULL;
	uint64_t object_identifier = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_object_identifier(
	          directory_entry,
	          &object_identifier,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "object_identifier",
	 object_identifier,
	 (uint64_t) 0x00000701ULL );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_object_identifier(
	          NULL,
	          &object_identifier,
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

	result = libfsrefs_directory_entry_get_object_identifier(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_utf8_name_size(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_utf8_name_size(
	          directory_entry,
	          &utf8_string_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_utf8_name_size(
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

	result = libfsrefs_directory_entry_get_utf8_name_size(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_utf8_name(
     libfsrefs_directory_entry_t *directory_entry )
{
	uint8_t utf8_string[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_utf8_name(
	          directory_entry,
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
	          "test",
	          5 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_utf8_name(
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

	result = libfsrefs_directory_entry_get_utf8_name(
	          directory_entry,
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

	result = libfsrefs_directory_entry_get_utf8_name(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_utf16_name_size(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_utf16_name_size(
	          directory_entry,
	          &utf16_string_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_utf16_name_size(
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

	result = libfsrefs_directory_entry_get_utf16_name_size(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_utf16_name(
     libfsrefs_directory_entry_t *directory_entry )
{
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_utf16_name(
	          directory_entry,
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
	 (uint16_t) 't' );

	FSREFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 4 ]",
	 utf16_string[ 4 ],
	 0 );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_utf16_name(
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

	result = libfsrefs_directory_entry_get_utf16_name(
	          directory_entry,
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

	result = libfsrefs_directory_entry_get_utf16_name(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_creation_time(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error = NULL;
	uint64_t filetime        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_creation_time(
	          directory_entry,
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_creation_time(
	          NULL,
	          &filetime,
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

	result = libfsrefs_directory_entry_get_creation_time(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_modification_time function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_modification_time(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error = NULL;
	uint64_t filetime        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_modification_time(
	          directory_entry,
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_modification_time(
	          NULL,
	          &filetime,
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

	result = libfsrefs_directory_entry_get_modification_time(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_access_time function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_access_time(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error = NULL;
	uint64_t filetime        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_access_time(
	          directory_entry,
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_access_time(
	          NULL,
	          &filetime,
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

	result = libfsrefs_directory_entry_get_access_time(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_entry_modification_time function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_entry_modification_time(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error = NULL;
	uint64_t filetime        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_entry_modification_time(
	          directory_entry,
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_entry_modification_time(
	          NULL,
	          &filetime,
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

	result = libfsrefs_directory_entry_get_entry_modification_time(
	          directory_entry,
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

/* Tests the libfsrefs_directory_entry_get_file_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_directory_entry_get_file_attribute_flags(
     libfsrefs_directory_entry_t *directory_entry )
{
	libcerror_error_t *error      = NULL;
	uint32_t file_attribute_flags = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libfsrefs_directory_entry_get_file_attribute_flags(
	          directory_entry,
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

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_directory_entry_get_file_attribute_flags(
	          NULL,
	          &file_attribute_flags,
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

	result = libfsrefs_directory_entry_get_file_attribute_flags(
	          directory_entry,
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
	uint8_t dir_values[ 72 ];

	libcerror_error_t *error                     = NULL;
	libfsrefs_directory_entry_t *directory_entry = NULL;
	libfsrefs_io_handle_t *io_handle             = NULL;
	libfsrefs_node_record_t *node_record         = NULL;
	int result                                   = 0;
#endif

	FSREFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSREFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

	FSREFS_TEST_RUN(
	 "libfsrefs_directory_entry_initialize",
	 fsrefs_test_directory_entry_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_directory_entry_free",
	 fsrefs_test_directory_entry_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_directory_entry_read_directory_values",
	 fsrefs_test_directory_entry_read_directory_values );

	FSREFS_TEST_RUN(
	 "libfsrefs_directory_entry_read_file_values",
	 fsrefs_test_directory_entry_read_file_values );

	FSREFS_TEST_RUN(
	 "libfsrefs_directory_entry_read_node_record",
	 fsrefs_test_directory_entry_read_node_record );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize directory entry for getter tests
	 */
	result = fsrefs_test_directory_entry_build_directory_values_data(
	          dir_values,
	          72 );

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

	result = libfsrefs_node_record_initialize(
	          &node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	node_record->key_data        = fsrefs_test_directory_entry_dir_key;
	node_record->key_data_size   = 12;
	node_record->value_data      = dir_values;
	node_record->value_data_size = 72;

	result = libfsrefs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_directory_entry_read_node_record(
	          directory_entry,
	          io_handle,
	          node_record,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_object_identifier",
	 fsrefs_test_directory_entry_get_object_identifier,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_utf8_name_size",
	 fsrefs_test_directory_entry_get_utf8_name_size,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_utf8_name",
	 fsrefs_test_directory_entry_get_utf8_name,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_utf16_name_size",
	 fsrefs_test_directory_entry_get_utf16_name_size,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_utf16_name",
	 fsrefs_test_directory_entry_get_utf16_name,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_creation_time",
	 fsrefs_test_directory_entry_get_creation_time,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_modification_time",
	 fsrefs_test_directory_entry_get_modification_time,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_access_time",
	 fsrefs_test_directory_entry_get_access_time,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_entry_modification_time",
	 fsrefs_test_directory_entry_get_entry_modification_time,
	 directory_entry );

	FSREFS_TEST_RUN_WITH_ARGS(
	 "libfsrefs_directory_entry_get_file_attribute_flags",
	 fsrefs_test_directory_entry_get_file_attribute_flags,
	 directory_entry );

	/* Clean up
	 */
	result = libfsrefs_directory_entry_free(
	          &directory_entry,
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
	if( directory_entry != NULL )
	{
		libfsrefs_directory_entry_free(
		 &directory_entry,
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
