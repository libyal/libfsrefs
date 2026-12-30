/*
 * Library volume type test program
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsrefs_test_functions.h"
#include "fsrefs_test_getopt.h"
#include "fsrefs_test_libbfio.h"
#include "fsrefs_test_libcerror.h"
#include "fsrefs_test_libclocale.h"
#include "fsrefs_test_libfsrefs.h"
#include "fsrefs_test_libuna.h"
#include "fsrefs_test_macros.h"
#include "fsrefs_test_memory.h"
#include "fsrefs_test_rwlock.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )
#include "../libfsrefs/libfsrefs_volume.h"
#endif

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsrefs_test_volume generate verbose output
#define FSREFS_TEST_VOLUME_VERBOSE
 */

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_volume_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "fsrefs_test_volume_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_volume_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "fsrefs_test_volume_get_wide_source";
	size_t source_length    = 0;
	size_t wide_source_size = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_volume_open_source(
     libfsrefs_volume_t **volume,
     const system_character_t *source,
     libcerror_error_t **error )
{
	static char *function = "fsrefs_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( libfsrefs_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsrefs_volume_open_wide(
	          *volume,
	          source,
	          LIBFSREFS_OPEN_READ,
	          error );
#else
	result = libfsrefs_volume_open(
	          *volume,
	          source,
	          LIBFSREFS_OPEN_READ,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libfsrefs_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_volume_close_source(
     libfsrefs_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "fsrefs_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libfsrefs_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libfsrefs_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfsrefs_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsrefs_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_volume_free(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_volume_initialize(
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

	volume = (libfsrefs_volume_t *) 0x12345678UL;

	result = libfsrefs_volume_initialize(
	          &volume,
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

	volume = NULL;

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_volume_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_volume_initialize(
		          &volume,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsrefs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
		/* Test libfsrefs_volume_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_volume_initialize(
		          &volume,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsrefs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsrefs_volume_free(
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

/* Tests the libfsrefs_volume_open function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error        = NULL;
	libfsrefs_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = fsrefs_test_volume_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsrefs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSREFS_OPEN_READ,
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
	result = libfsrefs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSREFS_OPEN_READ,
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
	result = libfsrefs_volume_free(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_volume_open with malloc failing
		 */
		result = libfsrefs_volume_initialize(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_volume_open(
		          volume,
		          narrow_source,
		          LIBFSREFS_OPEN_READ,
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
		result = libfsrefs_volume_free(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsrefs_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error        = NULL;
	libfsrefs_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = fsrefs_test_volume_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsrefs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSREFS_OPEN_READ,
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
	result = libfsrefs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSREFS_OPEN_READ,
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
	result = libfsrefs_volume_free(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_volume_open_wide with malloc failing
		 */
		result = libfsrefs_volume_initialize(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_volume_open_wide(
		          volume,
		          wide_source,
		          LIBFSREFS_OPEN_READ,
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
		result = libfsrefs_volume_free(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsrefs_volume_close function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_close(
     void )
{
	libcerror_error_t *error   = NULL;
	libfsrefs_volume_t *volume = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = libfsrefs_volume_close(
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

	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_volume_close(
	          volume,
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

	result = libfsrefs_volume_free(
	          &volume,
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
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_volume_open and libfsrefs_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error   = NULL;
	libfsrefs_volume_t *volume = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsrefs_volume_open_wide(
	          volume,
	          source,
	          LIBFSREFS_OPEN_READ,
	          &error );
#else
	result = libfsrefs_volume_open(
	          volume,
	          source,
	          LIBFSREFS_OPEN_READ,
	          &error );
#endif

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_volume_close(
	          volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsrefs_volume_open_wide(
	          volume,
	          source,
	          LIBFSREFS_OPEN_READ,
	          &error );
#else
	result = libfsrefs_volume_open(
	          volume,
	          source,
	          LIBFSREFS_OPEN_READ,
	          &error );
#endif

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_volume_close(
	          volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsrefs_volume_free(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsrefs_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_signal_abort(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_signal_abort(
	          volume,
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
	result = libfsrefs_volume_signal_abort(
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

/* Tests the libfsrefs_volume_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_utf8_name_size(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error  = NULL;
	size_t utf8_name_size     = 0;
	int result                = 0;
	int utf8_name_size_is_set = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_utf8_name_size(
	          volume,
	          &utf8_name_size,
	          &error );

	FSREFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_name_size_is_set = result;

	/* Test error cases
	 */
	result = libfsrefs_volume_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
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

	if( utf8_name_size_is_set != 0 )
	{
		result = libfsrefs_volume_get_utf8_name_size(
		          volume,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_volume_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_utf8_name(
     libfsrefs_volume_t *volume )
{
	uint8_t utf8_name[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;
	int utf8_name_is_set     = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          512,
	          &error );

	FSREFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_name_is_set = result;

	/* Test error cases
	 */
	result = libfsrefs_volume_get_utf8_name(
	          NULL,
	          utf8_name,
	          512,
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

	if( utf8_name_is_set != 0 )
	{
		result = libfsrefs_volume_get_utf8_name(
		          volume,
		          NULL,
		          512,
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

		result = libfsrefs_volume_get_utf8_name(
		          volume,
		          utf8_name,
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

		result = libfsrefs_volume_get_utf8_name(
		          volume,
		          utf8_name,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_volume_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_utf16_name_size(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error   = NULL;
	size_t utf16_name_size     = 0;
	int result                 = 0;
	int utf16_name_size_is_set = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_utf16_name_size(
	          volume,
	          &utf16_name_size,
	          &error );

	FSREFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_name_size_is_set = result;

	/* Test error cases
	 */
	result = libfsrefs_volume_get_utf16_name_size(
	          NULL,
	          &utf16_name_size,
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

	if( utf16_name_size_is_set != 0 )
	{
		result = libfsrefs_volume_get_utf16_name_size(
		          volume,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_volume_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_utf16_name(
     libfsrefs_volume_t *volume )
{
	uint16_t utf16_name[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;
	int utf16_name_is_set    = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          512,
	          &error );

	FSREFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_name_is_set = result;

	/* Test error cases
	 */
	result = libfsrefs_volume_get_utf16_name(
	          NULL,
	          utf16_name,
	          512,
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

	if( utf16_name_is_set != 0 )
	{
		result = libfsrefs_volume_get_utf16_name(
		          volume,
		          NULL,
		          512,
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

		result = libfsrefs_volume_get_utf16_name(
		          volume,
		          utf16_name,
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

		result = libfsrefs_volume_get_utf16_name(
		          volume,
		          utf16_name,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsrefs_volume_get_bytes_per_sector function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_bytes_per_sector(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error  = NULL;
	uint16_t bytes_per_sector = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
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
	result = libfsrefs_volume_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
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

	result = libfsrefs_volume_get_bytes_per_sector(
	          volume,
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

/* Tests the libfsrefs_volume_get_cluster_block_size function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_cluster_block_size(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error    = NULL;
	size32_t cluster_block_size = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_cluster_block_size(
	          volume,
	          &cluster_block_size,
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
	result = libfsrefs_volume_get_cluster_block_size(
	          NULL,
	          &cluster_block_size,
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

	result = libfsrefs_volume_get_cluster_block_size(
	          volume,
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

/* Tests the libfsrefs_volume_get_version function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_version(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint8_t major_version    = 0;
	uint8_t minor_version    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_version(
	          volume,
	          &major_version,
	          &minor_version,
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
	result = libfsrefs_volume_get_version(
	          NULL,
	          &major_version,
	          &minor_version,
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

	result = libfsrefs_volume_get_version(
	          volume,
	          NULL,
	          &minor_version,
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

	result = libfsrefs_volume_get_version(
	          volume,
	          &major_version,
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

/* Tests the libfsrefs_volume_get_serial_number function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_serial_number(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint64_t serial_number   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_serial_number(
	          volume,
	          &serial_number,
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
	result = libfsrefs_volume_get_serial_number(
	          NULL,
	          &serial_number,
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

	result = libfsrefs_volume_get_serial_number(
	          volume,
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

/* Tests the libfsrefs_volume_get_root_directory function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_get_root_directory(
     libfsrefs_volume_t *volume )
{
	libcerror_error_t *error             = NULL;
	libfsrefs_file_entry_t *root_entry   = NULL;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libfsrefs_volume_get_root_directory(
	          volume,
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

	/* Test error cases
	 */
	result = libfsrefs_volume_get_root_directory(
	          NULL,
	          &root_entry,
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

	result = libfsrefs_volume_get_root_directory(
	          volume,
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

	result = libfsrefs_volume_get_root_directory(
	          volume,
	          &root_entry,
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
	result = libfsrefs_file_entry_free(
	          &root_entry,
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
	if( root_entry != NULL )
	{
		libfsrefs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests libfsrefs_volume_open and libfsrefs_volume_open_wide error cases
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_open_error_cases(
     void )
{
	libcerror_error_t *error   = NULL;
	libfsrefs_volume_t *volume = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libfsrefs_volume_open error cases
	 */
	result = libfsrefs_volume_open(
	          NULL,
	          "nonexistent",
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open(
	          volume,
	          NULL,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open(
	          volume,
	          "nonexistent",
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open(
	          volume,
	          "nonexistent",
	          LIBFSREFS_ACCESS_FLAG_WRITE,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open(
	          volume,
	          "/nonexistent_fsrefs_test_volume_path",
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	/* Test libfsrefs_volume_open_wide error cases
	 */
	result = libfsrefs_volume_open_wide(
	          NULL,
	          L"nonexistent",
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open_wide(
	          volume,
	          L"nonexistent",
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open_wide(
	          volume,
	          L"nonexistent",
	          LIBFSREFS_ACCESS_FLAG_WRITE,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open_wide(
	          volume,
	          L"/nonexistent_fsrefs_test_volume_path",
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Clean up
	 */
	result = libfsrefs_volume_free(
	          &volume,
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
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( LIBFSREFS_HAVE_BFIO ) || ( defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) )

/* Tests the libfsrefs_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_open_file_io_handle(
     void )
{
	uint16_t utf16_name[ 64 ];
	uint8_t utf8_name[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsrefs_volume_t *volume       = NULL;
	uint8_t *volume_data             = NULL;
	size_t utf16_name_size           = 0;
	size_t utf8_name_size            = 0;
	size_t volume_data_size          = 0;
	uint64_t serial_number           = 0;
	size32_t cluster_block_size      = 0;
	uint16_t bytes_per_sector        = 0;
	uint8_t major_version            = 0;
	uint8_t minor_version            = 0;
	int result                       = 0;

	/* Build synthetic ReFS v1.2 volume in memory
	 */
	result = fsrefs_test_build_synthetic_volume_data(
	          &volume_data,
	          &volume_data_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Create an UNOPENED BFIO memory-range handle first
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          volume_data,
	          volume_data_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test opening with unopened BFIO handle (library opens and closes it)
	 */
	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify synthetic volume metadata values
	 */
	result = libfsrefs_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT16(
	 "bytes_per_sector",
	 bytes_per_sector,
	 512 );

	result = libfsrefs_volume_get_cluster_block_size(
	          volume,
	          &cluster_block_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT32(
	 "cluster_block_size",
	 cluster_block_size,
	 4096 );

	result = libfsrefs_volume_get_version(
	          volume,
	          &major_version,
	          &minor_version,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT8(
	 "major_version",
	 major_version,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT8(
	 "minor_version",
	 minor_version,
	 2 );

	result = libfsrefs_volume_get_serial_number(
	          volume,
	          &serial_number,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_UINT64(
	 "serial_number",
	 serial_number,
	 (uint64_t) 0x1122334455667788ULL );

	result = libfsrefs_volume_get_utf8_name_size(
	          volume,
	          &utf8_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_name_size",
	 utf8_name_size,
	 (size_t) 8 );

	result = libfsrefs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          (char *) utf8_name,
	          "TestVol",
	          8 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_volume_get_utf16_name_size(
	          volume,
	          &utf16_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_name_size",
	 utf16_name_size,
	 (size_t) 8 );

	result = libfsrefs_volume_get_utf16_name(
	          volume,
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
	 (uint16_t) 'T' );

	/* Test already-open error
	 */
	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Close and re-open to test clean-up on close
	 */
	result = libfsrefs_volume_close(
	          volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Free while still open to exercise close-on-free path
	 */
	result = libfsrefs_volume_free(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on libfsrefs_volume_open_file_io_handle
	 */
	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_ACCESS_FLAG_WRITE,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_read error paths on corrupted volume data:
	 * 1. Missing volume name key 0x510 -> open succeeds, name getters fail
	 */
	volume_data[ ( 34 * 16384 ) + 48 + 40 + 32 + 16 ] = 0x99;

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_volume_get_utf8_name_size(
	          volume,
	          &utf8_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_get_utf16_name_size(
	          volume,
	          &utf16_name_size,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          64,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_close(
	          volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	volume_data[ ( 34 * 16384 ) + 48 + 40 + 32 + 16 ] = 0x10;

	/* 2. Corrupt volume information object block 34
	 */
	volume_data[ ( 34 * 16384 ) + 48 + 3 ] = 0xff;

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_data[ ( 34 * 16384 ) + 48 + 3 ] = 0;

	/* 3. Corrupt objects tree root block 33
	 */
	volume_data[ ( 33 * 16384 ) + 48 + 3 ] = 0xff;

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_data[ ( 33 * 16384 ) + 48 + 3 ] = 0;

	/* 4. Corrupt container tree block 37
	 */
	volume_data[ ( 37 * 16384 ) + 48 + 3 ] = 0xff;

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_data[ ( 37 * 16384 ) + 48 + 3 ] = 0;

	/* 5. Corrupt checkpoint number of ministore trees = 0
	 */
	volume_data[ ( 31 * 16384 ) + 64 + 24 ] = 0;

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_data[ ( 31 * 16384 ) + 64 + 24 ] = 9;

	/* 6. Corrupt checkpoint self reference data offset
	 */
	volume_data[ ( 31 * 16384 ) + 48 + 11 ] = 0xff;

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_data[ ( 31 * 16384 ) + 48 + 11 ] = 0;

	/* 7. Corrupt superblock block number
	 */
	volume_data[ ( 30 * 16384 ) + 48 + 36 ] = 99;

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume_data[ ( 30 * 16384 ) + 48 + 36 ] = 2;

	/* 8. Corrupt volume header signature
	 */
	volume_data[ 3 ] = 'X';

	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libfsrefs_volume_free(
	 &volume,
	 NULL );
	libbfio_handle_free(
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
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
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

#endif /* defined( LIBFSREFS_HAVE_BFIO ) || ( defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) ) */

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

/* Tests internal volume error cases
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_internal_volume_open_read(
     void )
{
	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfsrefs_file_system_t *saved_file_system   = NULL;
	libfsrefs_internal_volume_t *internal_volume = NULL;
	libfsrefs_io_handle_t *saved_io_handle       = NULL;
	libfsrefs_objects_tree_t *saved_objects_tree = NULL;
	libfsrefs_volume_t *volume                   = NULL;
	uint8_t *volume_data                         = NULL;
	size_t volume_data_size                      = 0;
	uint8_t major_version                        = 0;
	uint8_t minor_version                        = 0;
	int result                                   = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	libfsrefs_file_entry_t *root_directory       = NULL;
	int number_of_malloc_fail_tests              = 6;
	int test_number                              = 0;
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

	result = libfsrefs_volume_initialize(
	          &volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfsrefs_internal_volume_t *) volume;

	/* Test libfsrefs_internal_volume_open_read error cases
	 */
	result = libfsrefs_internal_volume_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Missing io_handle
	 */
	saved_io_handle            = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libfsrefs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_signal_abort(
	          volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_volume_get_version(
	          volume,
	          &major_version,
	          &minor_version,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_volume->io_handle = saved_io_handle;

	/* Open volume and test already-set checks
	 */
	result = libfsrefs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* file_system already set
	 */
	result = libfsrefs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* objects_tree already set (temporarily hide file_system)
	 */
	saved_file_system            = internal_volume->file_system;
	internal_volume->file_system = NULL;

	result = libfsrefs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->file_system = saved_file_system;
	saved_file_system            = NULL;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* volume_header already set (temporarily hide file_system and objects_tree)
	 */
	saved_file_system             = internal_volume->file_system;
	saved_objects_tree            = internal_volume->objects_tree;
	internal_volume->file_system  = NULL;
	internal_volume->objects_tree = NULL;

	result = libfsrefs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->file_system  = saved_file_system;
	internal_volume->objects_tree = saved_objects_tree;
	saved_file_system             = NULL;
	saved_objects_tree            = NULL;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libfsrefs_internal_volume_get_volume_name_record error cases
	 */
	result = libfsrefs_internal_volume_get_volume_name_record(
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_internal_volume_get_volume_name_record(
	          internal_volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Already set
	 */
	result = libfsrefs_internal_volume_get_volume_name_record(
	          internal_volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSREFS_TEST_MEMORY )

	/* Test libfsrefs_volume_get_root_directory with malloc failing
	 */
	fsrefs_test_malloc_attempts_before_fail = 0;

	result = libfsrefs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	if( fsrefs_test_malloc_attempts_before_fail != -1 )
	{
		fsrefs_test_malloc_attempts_before_fail = -1;

		if( root_directory != NULL )
		{
			libfsrefs_file_entry_free(
			 &root_directory,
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
	/* Test libfsrefs_internal_volume_open_read with malloc failing
	 */
	libfsrefs_volume_close(
	 volume,
	 NULL );
	libfsrefs_volume_free(
	 &volume,
	 NULL );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libfsrefs_volume_initialize(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_internal_volume_open_read(
		          (libfsrefs_internal_volume_t *) volume,
		          file_io_handle,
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
		libfsrefs_volume_free(
		 &volume,
		 NULL );
	}
#else
	/* Clean up
	 */
	libfsrefs_volume_close(
	 volume,
	 NULL );
	libfsrefs_volume_free(
	 &volume,
	 NULL );
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) */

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
#if defined( HAVE_FSREFS_TEST_MEMORY )
	if( root_directory != NULL )
	{
		libfsrefs_file_entry_free(
		 &root_directory,
		 NULL );
	}
#endif
	if( volume != NULL )
	{
		libfsrefs_volume_free(
		 &volume,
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

#if defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

/* Tests volume functions with pthread_rwlock error injection
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_volume_read_write_lock(
     libfsrefs_volume_t *volume )
{
	uint16_t utf16_name[ 64 ];
	uint8_t utf8_name[ 64 ];

	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libfsrefs_file_entry_t *root_directory = NULL;
	libfsrefs_volume_t *temp_volume        = NULL;
	uint8_t *volume_data                   = NULL;
	size_t utf16_name_size                 = 0;
	size_t utf8_name_size                  = 0;
	size_t volume_data_size                = 0;
	uint64_t serial_number                 = 0;
	uint32_t cluster_block_size            = 0;
	uint16_t bytes_per_sector              = 0;
	uint8_t major_version                  = 0;
	uint8_t minor_version                  = 0;
	int result                             = 0;

	/* Test getters with rdlock / wrlock / unlock failing
	 */
	fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libfsrefs_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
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

	result = libfsrefs_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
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

	result = libfsrefs_volume_get_cluster_block_size(
	          volume,
	          &cluster_block_size,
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

	result = libfsrefs_volume_get_cluster_block_size(
	          volume,
	          &cluster_block_size,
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
	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_get_utf8_name_size(
	          volume,
	          &utf8_name_size,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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

	result = libfsrefs_volume_get_utf8_name_size(
	          volume,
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
	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          64,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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

	result = libfsrefs_volume_get_utf8_name(
	          volume,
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
	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_get_utf16_name_size(
	          volume,
	          &utf16_name_size,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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

	result = libfsrefs_volume_get_utf16_name_size(
	          volume,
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
	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          64,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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

	result = libfsrefs_volume_get_utf16_name(
	          volume,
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

	result = libfsrefs_volume_get_version(
	          volume,
	          &major_version,
	          &minor_version,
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

	result = libfsrefs_volume_get_version(
	          volume,
	          &major_version,
	          &minor_version,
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

	result = libfsrefs_volume_get_serial_number(
	          volume,
	          &serial_number,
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

	result = libfsrefs_volume_get_serial_number(
	          volume,
	          &serial_number,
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
	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		if( root_directory != NULL )
		{
			libfsrefs_file_entry_free(
			 &root_directory,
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

	result = libfsrefs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	if( root_directory != NULL )
	{
		libfsrefs_file_entry_free(
		 &root_directory,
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
	/* Test open_file_io_handle, close, and free with rwlock failures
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

	result = libfsrefs_volume_initialize(
	          &temp_volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_open_file_io_handle(
	          temp_volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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
	/* Close any partial open state before reopening temp_volume
	 */
	( (libfsrefs_internal_volume_t *) temp_volume )->file_io_handle = file_io_handle;

	libfsrefs_volume_close(
	 temp_volume,
	 NULL );

	/* Open temp_volume cleanly to test volume_close rwlock failures
	 */
	result = libfsrefs_volume_open_file_io_handle(
	          temp_volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_close(
	          temp_volume,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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

	result = libfsrefs_volume_close(
	          temp_volume,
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
	/* Test volume_close with io_handle_clear failing (memset fail)
	 */
#if defined( HAVE_FSREFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	result = libfsrefs_volume_open_file_io_handle(
	          temp_volume,
	          file_io_handle,
	          LIBFSREFS_OPEN_READ,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsrefs_test_memset_attempts_before_fail = 0;

	result = libfsrefs_volume_close(
	          temp_volume,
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
#endif /* defined( HAVE_FSREFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test volume_free with pthread_rwlock_destroy failing
	 */
	fsrefs_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfsrefs_volume_free(
	          &temp_volume,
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
	/* Test volume_free when volume_close fails (minimal file_io_handle + wrlock fail)
	 */
	result = libfsrefs_volume_initialize(
	          &temp_volume,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libfsrefs_internal_volume_t *) temp_volume )->file_io_handle = file_io_handle;

	fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libfsrefs_volume_free(
	          &temp_volume,
	          &error );

	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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
	/* Clean up
	 */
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
	if( root_directory != NULL )
	{
		libfsrefs_file_entry_free(
		 &root_directory,
		 NULL );
	}
	if( temp_volume != NULL )
	{
		libfsrefs_volume_free(
		 &temp_volume,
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

#endif /* defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	FILE *temp_file                  = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsrefs_volume_t *volume       = NULL;
	system_character_t *source       = NULL;
	uint8_t *volume_data             = NULL;
	size_t volume_data_size          = 0;
	size_t write_count               = 0;
	system_integer_t option          = 0;
	int created_temp_file            = 0;
	int result                       = 0;

	while( ( option = fsrefs_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSREFS_TEST_VOLUME_VERBOSE )
	libfsrefs_notify_set_verbose(
	 1 );
	libfsrefs_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FSREFS_TEST_RUN(
	 "libfsrefs_volume_initialize",
	 fsrefs_test_volume_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_volume_free",
	 fsrefs_test_volume_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_volume_close",
	 fsrefs_test_volume_close );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_open",
		 fsrefs_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_open_wide",
		 fsrefs_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_open_close",
		 fsrefs_test_volume_open_close,
		 source );

		/* Initialize test
		 */
		result = fsrefs_test_volume_open_source(
		          &volume,
		          source,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSREFS_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		FSREFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_signal_abort",
		 fsrefs_test_volume_signal_abort,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_bytes_per_sector",
		 fsrefs_test_volume_get_bytes_per_sector,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_cluster_block_size",
		 fsrefs_test_volume_get_cluster_block_size,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf8_name_size",
		 fsrefs_test_volume_get_utf8_name_size,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf8_name",
		 fsrefs_test_volume_get_utf8_name,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf16_name_size",
		 fsrefs_test_volume_get_utf16_name_size,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf16_name",
		 fsrefs_test_volume_get_utf16_name,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_version",
		 fsrefs_test_volume_get_version,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_serial_number",
		 fsrefs_test_volume_get_serial_number,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_root_directory",
		 fsrefs_test_volume_get_root_directory,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) && defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_read_write_lock",
		 fsrefs_test_volume_read_write_lock,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) && defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

		/* Clean up
		 */
		result = fsrefs_test_volume_close_source(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSREFS_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSREFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		FSREFS_TEST_RUN(
		 "libfsrefs_volume_open_error_cases",
		 fsrefs_test_volume_open_error_cases );

#if defined( LIBFSREFS_HAVE_BFIO ) || ( defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) )

		FSREFS_TEST_RUN(
		 "libfsrefs_volume_open_file_io_handle",
		 fsrefs_test_volume_open_file_io_handle );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

		FSREFS_TEST_RUN(
		 "libfsrefs_internal_volume_open_read",
		 fsrefs_test_internal_volume_open_read );

#endif

		/* Open synthetic volume via BFIO for getter tests
		 */
		result = fsrefs_test_build_synthetic_volume_data(
		          &volume_data,
		          &volume_data_size,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test file-based open / open_wide / close via temporary synthetic volume file
		 */
		temp_file = file_stream_open(
		             "fsrefs_test_volume.tmp",
		             FILE_STREAM_BINARY_OPEN_WRITE );

		if( temp_file != NULL )
		{
			write_count = file_stream_write(
			               temp_file,
			               volume_data,
			               volume_data_size );

			file_stream_close(
			 temp_file );

			temp_file = NULL;

			if( write_count == volume_data_size )
			{
				created_temp_file = 1;

				FSREFS_TEST_RUN_WITH_ARGS(
				 "libfsrefs_volume_open",
				 fsrefs_test_volume_open,
				 _SYSTEM_STRING( "fsrefs_test_volume.tmp" ) );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

				FSREFS_TEST_RUN_WITH_ARGS(
				 "libfsrefs_volume_open_wide",
				 fsrefs_test_volume_open_wide,
				 _SYSTEM_STRING( "fsrefs_test_volume.tmp" ) );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

				FSREFS_TEST_RUN_WITH_ARGS(
				 "libfsrefs_volume_open_close",
				 fsrefs_test_volume_open_close,
				 _SYSTEM_STRING( "fsrefs_test_volume.tmp" ) );

				remove(
				 "fsrefs_test_volume.tmp" );

				created_temp_file = 0;
			}
		}
		result = fsrefs_test_open_file_io_handle(
		          &file_io_handle,
		          volume_data,
		          volume_data_size,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsrefs_volume_initialize(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsrefs_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSREFS_OPEN_READ,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_signal_abort",
		 fsrefs_test_volume_signal_abort,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_bytes_per_sector",
		 fsrefs_test_volume_get_bytes_per_sector,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_cluster_block_size",
		 fsrefs_test_volume_get_cluster_block_size,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf8_name_size",
		 fsrefs_test_volume_get_utf8_name_size,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf8_name",
		 fsrefs_test_volume_get_utf8_name,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf16_name_size",
		 fsrefs_test_volume_get_utf16_name_size,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_utf16_name",
		 fsrefs_test_volume_get_utf16_name,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_version",
		 fsrefs_test_volume_get_version,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_serial_number",
		 fsrefs_test_volume_get_serial_number,
		 volume );

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_get_root_directory",
		 fsrefs_test_volume_get_root_directory,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) && defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

		FSREFS_TEST_RUN_WITH_ARGS(
		 "libfsrefs_volume_read_write_lock",
		 fsrefs_test_volume_read_write_lock,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) && defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

		/* Clean up
		 */
		result = fsrefs_test_volume_close_source(
		          &volume,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = fsrefs_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		FSREFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 volume_data );

		volume_data = NULL;

#endif /* defined( LIBFSREFS_HAVE_BFIO ) || ( defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) ) */
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( temp_file != NULL )
	{
		file_stream_close(
		 temp_file );
	}
	if( created_temp_file != 0 )
	{
		remove(
		 "fsrefs_test_volume.tmp" );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		fsrefs_test_volume_close_source(
		 &volume,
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
	return( EXIT_FAILURE );
}

