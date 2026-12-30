/*
 * Library debug functions test program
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

#include "../libfsrefs/libfsrefs_debug.h"
#include "../libfsrefs/libfsrefs_definitions.h"
#include "../libfsrefs/libfsrefs_libfdatetime.h"
#include "../libfsrefs/libfsrefs_libfguid.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

static uint8_t fsrefs_test_debug_filetime_data[ 8 ] = {
	0x00, 0x80, 0x3e, 0xd5, 0xde, 0xb1, 0x9d, 0x01 };

static uint8_t fsrefs_test_debug_guid_data[ 16 ] = {
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
	0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

static uint8_t fsrefs_test_debug_utf16_string_data[ 8 ] = {
	'T', 0, 'e', 0, 's', 0, 't', 0 };

static uint8_t fsrefs_test_debug_read_offsets_data[ 16 ] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

/* Tests the libfsrefs_debug_print_file_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_debug_print_file_attribute_flags(
     void )
{
	/* Test invocation of function only
	 */
	libfsrefs_debug_print_file_attribute_flags(
	 0x00000000UL );

	libfsrefs_debug_print_file_attribute_flags(
	 0xffffffffUL );

	return( 1 );
}

/* Tests the libfsrefs_debug_print_node_record_flags function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_debug_print_node_record_flags(
     void )
{
	/* Test invocation of function only
	 */
	libfsrefs_debug_print_node_record_flags(
	 0x0000 );

	libfsrefs_debug_print_node_record_flags(
	 0xffff );

	return( 1 );
}

/* Tests the libfsrefs_debug_print_node_type_flags function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_debug_print_node_type_flags(
     void )
{
	/* Test invocation of function only
	 */
	libfsrefs_debug_print_node_type_flags(
	 0x00 );

	libfsrefs_debug_print_node_type_flags(
	 0xff );

	return( 1 );
}

/* Tests the libfsrefs_debug_print_filetime_value function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_debug_print_filetime_value(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_debug_print_filetime_value(
	          "fsrefs_test_debug_print_filetime_value",
	          "filetime",
	          fsrefs_test_debug_filetime_data,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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
	result = libfsrefs_debug_print_filetime_value(
	          "fsrefs_test_debug_print_filetime_value",
	          "filetime",
	          NULL,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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

	result = libfsrefs_debug_print_filetime_value(
	          "fsrefs_test_debug_print_filetime_value",
	          "filetime",
	          fsrefs_test_debug_filetime_data,
	          4,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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

	/* Test libfsrefs_debug_print_filetime_value with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_debug_print_filetime_value(
	          "fsrefs_test_debug_print_filetime_value",
	          "filetime",
	          fsrefs_test_debug_filetime_data,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_debug_print_guid_value(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_debug_print_guid_value(
	          "fsrefs_test_debug_print_guid_value",
	          "guid",
	          fsrefs_test_debug_guid_data,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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
	result = libfsrefs_debug_print_guid_value(
	          "fsrefs_test_debug_print_guid_value",
	          "guid",
	          NULL,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

	result = libfsrefs_debug_print_guid_value(
	          "fsrefs_test_debug_print_guid_value",
	          "guid",
	          fsrefs_test_debug_guid_data,
	          8,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

	/* Test libfsrefs_debug_print_guid_value with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_debug_print_guid_value(
	          "fsrefs_test_debug_print_guid_value",
	          "guid",
	          fsrefs_test_debug_guid_data,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_debug_print_utf16_string_value(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_debug_print_utf16_string_value(
	          "fsrefs_test_debug_print_utf16_string_value",
	          "name",
	          fsrefs_test_debug_utf16_string_data,
	          8,
	          LIBFSREFS_ENDIAN_LITTLE,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_debug_print_utf16_string_value(
	          "fsrefs_test_debug_print_utf16_string_value",
	          "name",
	          NULL,
	          0,
	          LIBFSREFS_ENDIAN_LITTLE,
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
	result = libfsrefs_debug_print_utf16_string_value(
	          "fsrefs_test_debug_print_utf16_string_value",
	          "name",
	          fsrefs_test_debug_utf16_string_data,
	          3,
	          LIBFSREFS_ENDIAN_LITTLE,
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

	/* Test libfsrefs_debug_print_utf16_string_value with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_debug_print_utf16_string_value(
	          "fsrefs_test_debug_print_utf16_string_value",
	          "name",
	          fsrefs_test_debug_utf16_string_data,
	          8,
	          LIBFSREFS_ENDIAN_LITTLE,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_debug_print_read_offsets(
     void )
{
	uint8_t buffer[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	result = fsrefs_test_open_file_io_handle(
	          &file_io_handle,
	          fsrefs_test_debug_read_offsets_data,
	          16,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	FSREFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsrefs_debug_print_read_offsets(
	          file_io_handle,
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
	result = libfsrefs_debug_print_read_offsets(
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

	result = fsrefs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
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
#if defined( HAVE_DEBUG_OUTPUT )

	FSREFS_TEST_RUN(
	 "libfsrefs_debug_print_file_attribute_flags",
	 fsrefs_test_debug_print_file_attribute_flags );

	FSREFS_TEST_RUN(
	 "libfsrefs_debug_print_node_record_flags",
	 fsrefs_test_debug_print_node_record_flags );

	FSREFS_TEST_RUN(
	 "libfsrefs_debug_print_node_type_flags",
	 fsrefs_test_debug_print_node_type_flags );

	FSREFS_TEST_RUN(
	 "libfsrefs_debug_print_filetime_value",
	 fsrefs_test_debug_print_filetime_value );

	FSREFS_TEST_RUN(
	 "libfsrefs_debug_print_guid_value",
	 fsrefs_test_debug_print_guid_value );

	FSREFS_TEST_RUN(
	 "libfsrefs_debug_print_utf16_string_value",
	 fsrefs_test_debug_print_utf16_string_value );

	FSREFS_TEST_RUN(
	 "libfsrefs_debug_print_read_offsets",
	 fsrefs_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */
}
