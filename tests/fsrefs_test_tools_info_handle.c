/*
 * Tools info_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsrefs_test_functions.h"
#include "fsrefs_test_libbfio.h"
#include "fsrefs_test_libcerror.h"
#include "fsrefs_test_libfsrefs.h"
#include "fsrefs_test_macros.h"
#include "fsrefs_test_memory.h"
#include "fsrefs_test_unused.h"

#include "../fsrefstools/info_handle.h"

static system_character_t fsrefs_test_info_handle_control_string[ 6 ] = { 'A', 0x01, 0x1f, 0x7f, 'B', 0 };
#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
static unsigned char fsrefs_test_info_handle_c1_control_string[ 4 ]   = { 'A', 0xc2, 0x80, 'B' };
static unsigned char fsrefs_test_info_handle_surrogate_string[ 5 ]    = { 'A', 0xed, 0xa0, 0x80, 'B' };
static unsigned char fsrefs_test_info_handle_nonchar_bmp_string[ 5 ]  = { 'A', 0xef, 0xb7, 0x90, 'B' };
static unsigned char fsrefs_test_info_handle_nonchar_fffe_string[ 5 ] = { 'A', 0xef, 0xbf, 0xbe, 'B' };
static unsigned char fsrefs_test_info_handle_nonchar_high_string[ 6 ] = { 'A', 0xf0, 0x9f, 0xbf, 0xbe, 'B' };
static unsigned char fsrefs_test_info_handle_invalid_utf8_string[ 3 ] = { 'A', 0xff, 0 };
#endif

/* Helper to write a synthetic ReFS volume image to a file with optional leading offset bytes
 * Returns 1 if successful or -1 on error
 */
static int fsrefs_test_tools_info_handle_write_synthetic_volume_file(
            const system_character_t *filename,
            size_t leading_offset,
            libcerror_error_t **error )
{
	FILE *file_stream    = NULL;
	uint8_t *padding     = NULL;
	uint8_t *volume_data = NULL;
	size_t volume_size   = 0;
	size_t write_count   = 0;

	if( fsrefs_test_build_synthetic_volume_data(
	     &volume_data,
	     &volume_size,
	     error ) != 1 )
	{
		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	file_stream = file_stream_open_wide(
	               filename,
	               L"wb" );
#else
	file_stream = file_stream_open(
	               filename,
	               "wb" );
#endif
	if( file_stream == NULL )
	{
		goto on_error;
	}
	if( leading_offset > 0 )
	{
		padding = (uint8_t *) memory_allocate(
		                       leading_offset );

		if( padding == NULL )
		{
			goto on_error;
		}
		if( memory_set(
		     padding,
		     0,
		     leading_offset ) == NULL )
		{
			goto on_error;
		}
		write_count = file_stream_write(
		               file_stream,
		               padding,
		               leading_offset );

		memory_free(
		 padding );

		padding = NULL;

		if( write_count != leading_offset )
		{
			goto on_error;
		}
	}
	write_count = file_stream_write(
	               file_stream,
	               volume_data,
	               volume_size );

	memory_free(
	 volume_data );

	volume_data = NULL;

	if( write_count != volume_size )
	{
		goto on_error;
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		goto on_error;
	}
	return( 1 );

on_error:
	if( padding != NULL )
	{
		memory_free(
		 padding );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( -1 );
}

/* Tests the fsrefstools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "0" ),
	          2,
	          &value_64bit,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890" ),
	          11,
	          &value_64bit,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 1234567890ULL );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+512" ),
	          5,
	          &value_64bit,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 512 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-42" ),
	          4,
	          &value_64bit,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT64(
	 "value_64bit",
	 (int64_t) value_64bit,
	 (int64_t) -42 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "99" ),
	          2,
	          &value_64bit,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 99 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          2,
	          &value_64bit,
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

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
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

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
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

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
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

	result = fsrefstools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a4" ),
	          5,
	          &value_64bit,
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          0,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "info_handle->abort",
	 info_handle->abort,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_set_bodyfile function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_set_bodyfile(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_set_bodyfile(
	          NULL,
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.bodyfile" ),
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

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_bodyfile(
	          info_handle,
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

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_dir_fsrefs_test/bodyfile" ),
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

	/* Test regular cases
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.bodyfile" ),
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle->bodyfile_stream",
	 info_handle->bodyfile_stream );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test bodyfile already set
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.bodyfile" ),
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

	file_stream_close(
	 info_handle->bodyfile_stream );

	info_handle->bodyfile_stream = NULL;

#if defined( HAVE_UNLINK )
	unlink(
	 "fsrefs_test_tools_info_handle.bodyfile" );
#endif

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( info_handle != NULL )
	{
		if( info_handle->bodyfile_stream != NULL )
		{
			file_stream_close(
			 info_handle->bodyfile_stream );

			info_handle->bodyfile_stream = NULL;
		}
		info_handle_free(
		 &info_handle,
		 NULL );
	}
#if defined( HAVE_UNLINK )
	unlink(
	 "fsrefs_test_tools_info_handle.bodyfile" );
#endif
	return( 0 );
}

/* Tests the info_handle_set_volume_offset function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_set_volume_offset(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "512" ),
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

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_volume_offset(
	          info_handle,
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

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "invalid" ),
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

	/* Test regular cases
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT64(
	 "info_handle->volume_offset",
	 (int64_t) info_handle->volume_offset,
	 (int64_t) 512 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input and info_handle_close_input functions
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_open_close_input(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.raw" ),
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

	result = info_handle_close_input(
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

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_open_input(
	          info_handle,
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

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "" ),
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

	info_handle->volume_offset = -1;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.raw" ),
	          &error );

	info_handle->volume_offset = 0;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsrefs_test_nonexistent_volume_file" ),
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

	result = info_handle_close_input(
	          info_handle,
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

	/* Test regular open and close with a synthetic volume file at offset 512
	 */
	result = fsrefs_test_tools_info_handle_write_synthetic_volume_file(
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.raw" ),
	          512,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.raw" ),
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_UNLINK )
	unlink(
	 "fsrefs_test_tools_info_handle.raw" );
#endif

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
#if defined( HAVE_UNLINK )
	unlink(
	 "fsrefs_test_tools_info_handle.raw" );
#endif
	return( 0 );
}

/* Tests the info_handle_name_value_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_name_value_fprint(
     void )
{
	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          4,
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

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          4,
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

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "Test" ),
	          (size_t) SSIZE_MAX,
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

	/* Test regular cases
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "TestFile.txt" ),
	          12,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          fsrefs_test_info_handle_control_string,
	          5,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_name_value_fprint(
	          info_handle,
	          (const system_character_t *) fsrefs_test_info_handle_c1_control_string,
	          4,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          (const system_character_t *) fsrefs_test_info_handle_surrogate_string,
	          5,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          (const system_character_t *) fsrefs_test_info_handle_nonchar_bmp_string,
	          5,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          (const system_character_t *) fsrefs_test_info_handle_nonchar_fffe_string,
	          5,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          (const system_character_t *) fsrefs_test_info_handle_nonchar_high_string,
	          6,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          (const system_character_t *) fsrefs_test_info_handle_invalid_utf8_string,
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
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( HAVE_FSREFS_TEST_MEMORY )

	/* Test info_handle_name_value_fprint with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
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

	fclose(
	 notify_stream );

	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_file_entry_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_file_entry_fprint(
     void )
{
	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_file_entry_fprint(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          _SYSTEM_STRING( "file.txt" ),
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

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_file_entry_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "file.txt" ),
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

	/* Test regular cases
	 */
	result = info_handle_file_entry_fprint(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_entry_fprint(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          _SYSTEM_STRING( "file.txt" ),
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_file_entry_fprint(
	          info_handle,
	          NULL,
	          (const system_character_t *) fsrefs_test_info_handle_invalid_utf8_string,
	          _SYSTEM_STRING( "file.txt" ),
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

	result = info_handle_file_entry_fprint(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          (const system_character_t *) fsrefs_test_info_handle_invalid_utf8_string,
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
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	fclose(
	 notify_stream );

	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_volume_fprint and info_handle_file_system_hierarchy_fprint functions
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_info_handle_volume_and_hierarchy_fprint(
     void )
{
	FILE *bodyfile_stream               = NULL;
	FILE *notify_stream                 = NULL;
	info_handle_t *info_handle          = NULL;
	libcerror_error_t *error            = NULL;
	libfsrefs_file_entry_t *root_entry  = NULL;
	int result                          = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 32;
	int number_of_memcpy_fail_tests     = 16;
	int test_number                     = 0;
#endif

	/* Test error cases with NULL info_handle
	 */
	result = info_handle_volume_fprint(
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

	result = info_handle_file_system_hierarchy_fprint(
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

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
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

	/* Initialize handle and open synthetic volume
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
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

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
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

	/* Test printing with an unopened volume
	 */
	result = info_handle_volume_fprint(
	          info_handle,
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

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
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

	/* Write synthetic ReFS volume image and open it
	 */
	result = fsrefs_test_tools_info_handle_write_synthetic_volume_file(
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.raw" ),
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsrefs_test_tools_info_handle.raw" ),
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular info_handle_volume_fprint
	 */
	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular info_handle_file_system_hierarchy_fprint
	 */
	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test info_handle_file_system_hierarchy_fprint with bodyfile_stream set
	 */
	bodyfile_stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "bodyfile_stream",
	 bodyfile_stream );

	info_handle->bodyfile_stream = bodyfile_stream;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	info_handle->bodyfile_stream = NULL;

	fclose(
	 bodyfile_stream );

	bodyfile_stream = NULL;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	/* Test info_handle_file_system_hierarchy_fprint_file_entry with invalid UTF-8 path
	 */
	result = libfsrefs_volume_get_root_directory(
	          info_handle->input_volume,
	          &root_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "root_entry",
	 root_entry );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	bodyfile_stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "bodyfile_stream",
	 bodyfile_stream );

	info_handle->bodyfile_stream = bodyfile_stream;

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          root_entry,
	          (const system_character_t *) fsrefs_test_info_handle_invalid_utf8_string,
	          &error );

	info_handle->bodyfile_stream = NULL;

	fclose(
	 bodyfile_stream );

	bodyfile_stream = NULL;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsrefs_file_entry_free(
	          &root_entry,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "root_entry",
	 root_entry );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( HAVE_FSREFS_TEST_MEMORY )

	/* Test info_handle_volume_fprint with malloc failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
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
	/* Test info_handle_volume_fprint with memcpy failing
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsrefs_test_memcpy_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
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
	}
	/* Test info_handle_file_system_hierarchy_fprint with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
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
	/* Test info_handle_file_system_hierarchy_fprint with memcpy failing
	 */
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		fsrefs_test_memcpy_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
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
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_UNLINK )
	unlink(
	 "fsrefs_test_tools_info_handle.raw" );
#endif

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( root_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( bodyfile_stream != NULL )
	{
		fclose(
		 bodyfile_stream );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( info_handle != NULL )
	{
		info_handle->bodyfile_stream = NULL;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
#if defined( HAVE_UNLINK )
	unlink(
	 "fsrefs_test_tools_info_handle.raw" );
#endif
	return( 0 );
}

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

	FSREFS_TEST_RUN(
	 "fsrefstools_system_string_copy_from_64_bit_in_decimal",
	 fsrefs_test_tools_system_string_copy_from_64_bit_in_decimal );

	FSREFS_TEST_RUN(
	 "info_handle_initialize",
	 fsrefs_test_tools_info_handle_initialize );

	FSREFS_TEST_RUN(
	 "info_handle_free",
	 fsrefs_test_tools_info_handle_free );

	FSREFS_TEST_RUN(
	 "info_handle_signal_abort",
	 fsrefs_test_tools_info_handle_signal_abort );

	FSREFS_TEST_RUN(
	 "info_handle_set_bodyfile",
	 fsrefs_test_tools_info_handle_set_bodyfile );

	FSREFS_TEST_RUN(
	 "info_handle_set_volume_offset",
	 fsrefs_test_tools_info_handle_set_volume_offset );

	FSREFS_TEST_RUN(
	 "info_handle_open_close_input",
	 fsrefs_test_tools_info_handle_open_close_input );

	FSREFS_TEST_RUN(
	 "info_handle_name_value_fprint",
	 fsrefs_test_tools_info_handle_name_value_fprint );

	FSREFS_TEST_RUN(
	 "info_handle_file_entry_fprint",
	 fsrefs_test_tools_info_handle_file_entry_fprint );

	FSREFS_TEST_RUN(
	 "info_handle_volume_and_hierarchy_fprint",
	 fsrefs_test_tools_info_handle_volume_and_hierarchy_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
