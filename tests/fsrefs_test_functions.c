/*
 * Functions for testing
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsrefs_test_libbfio.h"
#include "fsrefs_test_libcerror.h"
#include "fsrefs_test_libclocale.h"
#include "fsrefs_test_libuna.h"

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "fsrefs_test_get_narrow_source";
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
int fsrefs_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "fsrefs_test_get_wide_source";
	size_t wide_source_size = 0;
	size_t source_length    = 0;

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
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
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

/* Copies a string of a decimal value to a 64-bit value
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_system_string_copy_from_64_bit_in_decimal(
     const system_character_t *string,
     size_t string_size,
     uint64_t *value_64bit,
     libcerror_error_t **error )
{
	static char *function              = "fsrefs_test_system_string_copy_from_64_bit_in_decimal";
	size_t string_index                = 0;
	system_character_t character_value = 0;
	uint8_t maximum_string_index       = 20;
	int8_t sign                        = 1;

	if( string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid string.",
		 function );

		return( -1 );
	}
	if( string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	if( value_64bit == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid value 64-bit.",
		 function );

		return( -1 );
	}
	*value_64bit = 0;

	if( string[ string_index ] == (system_character_t) '-' )
	{
		string_index++;
		maximum_string_index++;

		sign = -1;
	}
	else if( string[ string_index ] == (system_character_t) '+' )
	{
		string_index++;
		maximum_string_index++;
	}
	while( string_index < string_size )
	{
		if( string[ string_index ] == 0 )
		{
			break;
		}
		if( string_index > (size_t) maximum_string_index )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
			 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_LARGE,
			 "%s: string too large.",
			 function );

			return( -1 );
		}
		*value_64bit *= 10;

		if( ( string[ string_index ] >= (system_character_t) '0' )
		 && ( string[ string_index ] <= (system_character_t) '9' ) )
		{
			character_value = (system_character_t) ( string[ string_index ] - (system_character_t) '0' );
		}
		else
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_UNSUPPORTED_VALUE,
			 "%s: unsupported character value: %" PRIc_SYSTEM " at index: %d.",
			 function,
			 string[ string_index ],
			 string_index );

			return( -1 );
		}
		*value_64bit += character_value;

		string_index++;
	}
	if( sign == -1 )
	{
		*value_64bit *= (uint64_t) -1;
	}
	return( 1 );
}

/* Creates a file IO handle for test data
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function = "fsrefs_test_open_file_io_handle";

	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libbfio_memory_range_initialize(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_memory_range_set(
	     *file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set memory range of file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file IO handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
	return( -1 );
}

/* Closes a file IO handle for test data
 * Returns 0 if successful or -1 on error
 */
int fsrefs_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsrefs_test_close_file_io_handle";
	int result            = 0;

	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libbfio_handle_close(
	     *file_io_handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file IO handle.",
		 function );

		result = -1;
	}
	if( libbfio_handle_free(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file IO handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Helper to write a v1 block reference (24 bytes)
 */
static void fsrefs_test_write_block_reference_v1(
             uint8_t *buffer,
             uint64_t block_number )
{
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 0 ] ),
	 block_number );

	buffer[ 10 ] = 1;
	buffer[ 11 ] = 8;

	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 12 ] ),
	 4 );
}

/* Helper to write a valid 324-byte file values ministore node buffer
 */
static void fsrefs_test_write_file_values_node(
             uint8_t *buffer )
{
	uint8_t attr_key[ 22 ];

	attr_key[ 0 ]  = 0x00;
	attr_key[ 1 ]  = 0x00;
	attr_key[ 2 ]  = 0x00;
	attr_key[ 3 ]  = 0x00;
	attr_key[ 4 ]  = 0x00;
	attr_key[ 5 ]  = 0x00;
	attr_key[ 6 ]  = 0x00;
	attr_key[ 7 ]  = 0x00;
	attr_key[ 8 ]  = 0x80;
	attr_key[ 9 ]  = 0x00;
	attr_key[ 10 ] = 0x00;
	attr_key[ 11 ] = 0x00;
	attr_key[ 12 ] = '$';
	attr_key[ 13 ] = 0x00;
	attr_key[ 14 ] = 'D';
	attr_key[ 15 ] = 0x00;
	attr_key[ 16 ] = 'A';
	attr_key[ 17 ] = 0x00;
	attr_key[ 18 ] = 'T';
	attr_key[ 19 ] = 0x00;
	attr_key[ 20 ] = 'A';
	attr_key[ 21 ] = 0x00;

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 168 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 4 ] ),
	 36 );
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
	     attr_key,
	     22 ) == NULL )
	{
		return;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 240 + 4 ] ),
	 60 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 240 + 8 ] ),
	 8 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 320 ] ),
	 32 );
}

/* Builds a synthetic 40-block (655360-byte) ReFS v1.2 volume image in memory
 * Returns 1 if successful or -1 on error
 */
int fsrefs_test_build_synthetic_volume_data(
     uint8_t **data,
     size_t *data_size,
     libcerror_error_t **error )
{
	uint8_t *block        = NULL;
	uint8_t *image        = NULL;
	uint8_t *node         = NULL;
	uint8_t *record       = NULL;
	static char *function = "fsrefs_test_build_synthetic_volume_data";
	size_t block_size     = 16384;
	size_t total_size     = 40 * 16384;
	uint32_t tree_index   = 0;

	if( data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid data.",
		 function );

		return( -1 );
	}
	if( data_size == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid data size.",
		 function );

		return( -1 );
	}
	image = (uint8_t *) memory_allocate(
	                     total_size );

	if( image == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create synthetic volume image.",
		 function );

		return( -1 );
	}
	if( memory_set(
	     image,
	     0,
	     total_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear synthetic volume image.",
		 function );

		memory_free(
		 image );

		return( -1 );
	}
	/* Block 0: Volume header (ReFS v1.2, 512 bytes/sector, 8 sectors/cluster = 4096, metadata block = 16384)
	 */
	block = &( image[ 0 ] );

	block[ 3 ]  = 'R';
	block[ 4 ]  = 'e';
	block[ 5 ]  = 'F';
	block[ 6 ]  = 'S';
	block[ 16 ] = 'F';
	block[ 17 ] = 'S';
	block[ 18 ] = 'R';
	block[ 19 ] = 'S';

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 24 ] ),
	 (uint64_t) 1280 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 32 ] ),
	 512 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 36 ] ),
	 8 );

	block[ 40 ] = 1;
	block[ 41 ] = 2;

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 56 ] ),
	 0x1122334455667788ULL );

	/* Block 30: Superblock
	 */
	block = &( image[ 30 * block_size ] );

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 30 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 48 + 32 ] ),
	 96 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 48 + 36 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 48 + 40 ] ),
	 112 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 48 + 44 ] ),
	 24 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 96 ] ),
	 (uint64_t) 31 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 104 ] ),
	 (uint64_t) 32 );
	fsrefs_test_write_block_reference_v1(
	 &( block[ 112 ] ),
	 30 );

	/* Block 31: Primary checkpoint (sequence_number = 2, 9 ministore trees)
	 */
	block = &( image[ 31 * block_size ] );

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 31 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 48 + 4 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ 48 + 6 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 48 + 8 ] ),
	 160 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 48 + 12 ] ),
	 24 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 64 + 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block[ 64 + 24 ] ),
	 9 );

	fsrefs_test_write_block_reference_v1(
	 &( block[ 160 ] ),
	 31 );

	for( tree_index = 0;
	     tree_index < 9;
	     tree_index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( block[ 92 + ( tree_index * 4 ) ] ),
		 184 + ( tree_index * 24 ) );

		fsrefs_test_write_block_reference_v1(
		 &( block[ 184 + ( tree_index * 24 ) ] ),
		 ( tree_index == 0 ) ? 33 : 37 );
	}
	/* Block 32: Secondary checkpoint (sequence_number = 1)
	 */
	if( memory_copy(
	     &( image[ 32 * block_size ] ),
	     &( image[ 31 * block_size ] ),
	     512 ) == NULL )
	{
		memory_free(
		 image );

		return( -1 );
	}
	block = &( image[ 32 * block_size ] );

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 32 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 64 + 0 ] ),
	 (uint64_t) 1 );
	fsrefs_test_write_block_reference_v1(
	 &( block[ 160 ] ),
	 32 );

	/* Block 33: Objects tree root node (0x500 -> 34, 0x600 -> 35, 0x701 -> 36)
	 */
	block = &( image[ 33 * block_size ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 33 );

	node = &( block[ 48 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 0 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( node[ 4 ] ),
	 36 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 4 ] ),
	 224 );
	node[ 40 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 16 ] ),
	 224 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 20 ] ),
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 24 ] ),
	 236 );

	/* Record 0: 0x00000500 -> block 34
	 */
	record = &( node[ 40 + 32 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 32 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 24 );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 16 + 8 ] ),
	 0x00000500ULL );
	fsrefs_test_write_block_reference_v1(
	 &( record[ 32 ] ),
	 34 );

	/* Record 1: 0x00000600 -> block 35
	 */
	record = &( node[ 40 + 96 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 32 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 24 );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 16 + 8 ] ),
	 0x00000600ULL );
	fsrefs_test_write_block_reference_v1(
	 &( record[ 32 ] ),
	 35 );

	/* Record 2: 0x00000701 -> block 36
	 */
	record = &( node[ 40 + 160 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 32 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 24 );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 16 + 8 ] ),
	 0x00000701ULL );
	fsrefs_test_write_block_reference_v1(
	 &( record[ 32 ] ),
	 36 );

	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 224 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 228 ] ),
	 96 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 232 ] ),
	 160 );

	/* Block 34: Volume information object (key 0x510 -> "TestVol" UTF-16LE)
	 */
	block = &( image[ 34 * block_size ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 34 );

	node = &( block[ 48 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 0 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( node[ 4 ] ),
	 36 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 4 ] ),
	 80 );
	node[ 40 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 16 ] ),
	 80 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 20 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 24 ] ),
	 84 );

	record = &( node[ 40 + 32 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 48 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 14 );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 16 ] ),
	 0x00000510ULL );
	record[ 24 ] = 'T';
	record[ 26 ] = 'e';
	record[ 28 ] = 's';
	record[ 30 ] = 't';
	record[ 32 ] = 'V';
	record[ 34 ] = 'o';
	record[ 36 ] = 'l';

	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 80 ] ),
	 32 );

	/* Block 35: Root directory object (flags = 0x02, 3 records: non-0x30, subdir, file.txt)
	 */
	block = &( image[ 35 * block_size ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 35 );

	node = &( block[ 48 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 0 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( node[ 4 ] ),
	 36 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 4 ] ),
	 600 );
	node[ 40 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 16 ] ),
	 600 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 20 ] ),
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 24 ] ),
	 612 );

	/* Record 0 at nh+32: non-0x0030 metadata record (size=32)
	 */
	record = &( node[ 40 + 32 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 32 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 4 );
	record[ 16 ] = 0x20;

	/* Record 1 at nh+64: directory "subdir" -> object 0x701 (size=128)
	 */
	record = &( node[ 40 + 64 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 128 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 32 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 72 );
	record[ 16 ] = 0x30;
	record[ 18 ] = 0x02;
	record[ 20 ] = 's';
	record[ 22 ] = 'u';
	record[ 24 ] = 'b';
	record[ 26 ] = 'd';
	record[ 28 ] = 'i';
	record[ 30 ] = 'r';
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 32 + 0 ] ),
	 0x00000701ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 32 + 16 ] ),
	 0x01d0000000000010ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 32 + 24 ] ),
	 0x01d0000000000020ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 32 + 32 ] ),
	 0x01d0000000000030ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( record[ 32 + 40 ] ),
	 0x01d0000000000040ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 32 + 64 ] ),
	 0x00000010UL );

	/* Record 2 at nh+192: file "file.txt" (size=384)
	 */
	record = &( node[ 40 + 192 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 384 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 324 );
	record[ 16 ] = 0x30;
	record[ 18 ] = 0x01;
	record[ 20 ] = 'f';
	record[ 22 ] = 'i';
	record[ 24 ] = 'l';
	record[ 26 ] = 'e';
	record[ 28 ] = '.';
	record[ 30 ] = 't';
	record[ 32 ] = 'x';
	record[ 34 ] = 't';
	fsrefs_test_write_file_values_node(
	 &( record[ 40 ] ) );

	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 600 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 604 ] ),
	 64 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 608 ] ),
	 192 );

	/* Block 36: Subdirectory 0x701 root BRANCH node (flags = 0x03) -> leaf block 38
	 */
	block = &( image[ 36 * block_size ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 36 );

	node = &( block[ 48 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 0 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( node[ 4 ] ),
	 36 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 4 ] ),
	 96 );
	node[ 40 + 13 ] = 0x03;
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 16 ] ),
	 96 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 20 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 24 ] ),
	 100 );

	record = &( node[ 40 + 32 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 24 );
	record[ 16 ] = 0x30;
	record[ 18 ] = 0x01;
	fsrefs_test_write_block_reference_v1(
	 &( record[ 24 ] ),
	 38 );

	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 96 ] ),
	 32 );

	/* Block 37: Empty root ministore node (flags = 0x02, 0 records) for container trees
	 */
	block = &( image[ 37 * block_size ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 37 );

	node = &( block[ 48 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 0 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( node[ 4 ] ),
	 36 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 4 ] ),
	 32 );
	node[ 40 + 13 ] = 0x02;
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 16 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 20 ] ),
	 0 );

	/* Block 38: Leaf sub-node for subdirectory 0x701 (flags = 0x00, 1 file "nested.txt")
	 */
	block = &( image[ 38 * block_size ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 (uint64_t) 38 );

	node = &( block[ 48 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 0 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( node[ 4 ] ),
	 36 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 0 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 4 ] ),
	 432 );
	node[ 40 + 13 ] = 0x00;
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 16 ] ),
	 432 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 20 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 24 ] ),
	 436 );

	record = &( node[ 40 + 32 ] );
	byte_stream_copy_from_uint32_little_endian(
	 &( record[ 0 ] ),
	 400 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 6 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 10 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record[ 12 ] ),
	 324 );
	record[ 16 ] = 0x30;
	record[ 18 ] = 0x01;
	record[ 20 ] = 'n';
	record[ 22 ] = 'e';
	record[ 24 ] = 's';
	record[ 26 ] = 't';
	record[ 28 ] = 'e';
	record[ 30 ] = 'd';
	record[ 32 ] = '.';
	record[ 34 ] = 't';
	record[ 36 ] = 'x';
	record[ 38 ] = 't';
	fsrefs_test_write_file_values_node(
	 &( record[ 40 ] ) );

	byte_stream_copy_from_uint32_little_endian(
	 &( node[ 40 + 432 ] ),
	 32 );

	*data      = image;
	*data_size = total_size;

	return( 1 );
}

