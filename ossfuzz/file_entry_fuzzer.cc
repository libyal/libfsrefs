/*
 * OSS-Fuzz target for libfsrefs file_entry type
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libfsrefs.h"

#if !defined( LIBFSREFS_HAVE_BFIO )

/* Opens a volume using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBFSREFS_EXTERN \
int libfsrefs_volume_open_file_io_handle(
     libfsrefs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsrefs_error_t **error );

#endif /* !defined( LIBFSREFS_HAVE_BFIO ) */

/* Limits on the traversal to bound the time a single input takes
 */
#define FUZZER_FILE_ENTRY_DEPTH_LIMIT 4
#define FUZZER_FILE_ENTRY_PER_DIRECTORY_LIMIT 16
#define FUZZER_FILE_ENTRY_TOTAL_LIMIT 256

/* Exercises a file entry and its sub file entries using the typed accessors
 * Returns 1 if successful or -1 on error
 */
int file_entry_fuzzer_exercise_file_entry(
     libfsrefs_file_entry_t *file_entry,
     int depth,
     int *number_of_traversed_file_entries )
{
	uint8_t utf8_string[ 64 ]   = { 0 };
	uint16_t utf16_string[ 32 ] = { 0 };

	libfsrefs_file_entry_t *sub_file_entry = NULL;
	size_t utf8_string_size                = 0;
	size_t utf16_string_size               = 0;
	uint64_t filetime                      = 0;
	uint32_t file_attribute_flags          = 0;
	int number_of_sub_file_entries         = 0;
	int result                             = 1;
	int sub_file_entry_index               = 0;

	if( file_entry == NULL )
	{
		return( -1 );
	}
	( *number_of_traversed_file_entries )++;

	if( libfsrefs_file_entry_get_creation_time(
	     file_entry,
	     &filetime,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_modification_time(
	     file_entry,
	     &filetime,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_access_time(
	     file_entry,
	     &filetime,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_entry_modification_time(
	     file_entry,
	     &filetime,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_file_attribute_flags(
	     file_entry,
	     &file_attribute_flags,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_utf8_name_size(
	     file_entry,
	     &utf8_string_size,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_utf8_name(
	     file_entry,
	     utf8_string,
	     64,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_utf16_name_size(
	     file_entry,
	     &utf16_string_size,
	     NULL ) == -1 )
	{
		result = -1;
	}
	if( libfsrefs_file_entry_get_utf16_name(
	     file_entry,
	     utf16_string,
	     32,
	     NULL ) == -1 )
	{
		result = -1;
	}
	/* Use the decoded values as a sink to keep them live
	 */
	if( ( (uint8_t) filetime ^ (uint8_t) file_attribute_flags ^ utf8_string[ 0 ] ^ (uint8_t) utf16_string[ 0 ] ) != 0 )
	{
		/* No action required
		 */
	}
	if( ( depth >= FUZZER_FILE_ENTRY_DEPTH_LIMIT )
	 || ( ( *number_of_traversed_file_entries ) > FUZZER_FILE_ENTRY_TOTAL_LIMIT ) )
	{
		return( 1 );
	}
	if( libfsrefs_file_entry_get_number_of_sub_file_entries(
	     file_entry,
	     &number_of_sub_file_entries,
	     NULL ) == -1 )
	{
		return( -1 );
	}
	for( sub_file_entry_index = 0;
	     ( sub_file_entry_index < number_of_sub_file_entries )
	  && ( sub_file_entry_index < FUZZER_FILE_ENTRY_PER_DIRECTORY_LIMIT )
	  && ( ( *number_of_traversed_file_entries ) <= FUZZER_FILE_ENTRY_TOTAL_LIMIT );
	     sub_file_entry_index++ )
	{
		sub_file_entry = NULL;

		if( libfsrefs_file_entry_get_sub_file_entry_by_index(
		     file_entry,
		     sub_file_entry_index,
		     &sub_file_entry,
		     NULL ) == 1 )
		{
			file_entry_fuzzer_exercise_file_entry(
			 sub_file_entry,
			 depth + 1,
			 number_of_traversed_file_entries );

			libfsrefs_file_entry_free(
			 &sub_file_entry,
			 NULL );
		}
	}
	return( result );
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libfsrefs_file_entry_t *root_directory = NULL;
	libfsrefs_volume_t *volume             = NULL;
	int number_of_traversed_file_entries   = 0;

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsrefs_volume_initialize(
	     &volume,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsrefs_volume_open_file_io_handle(
	     volume,
	     file_io_handle,
	     LIBFSREFS_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libfsrefs;
	}
	if( libfsrefs_volume_get_root_directory(
	     volume,
	     &root_directory,
	     NULL ) == 1 )
	{
		file_entry_fuzzer_exercise_file_entry(
		 root_directory,
		 0,
		 &number_of_traversed_file_entries );

		libfsrefs_file_entry_free(
		 &root_directory,
		 NULL );
	}
	libfsrefs_volume_close(
	 volume,
	 NULL );

on_error_libfsrefs:
	libfsrefs_volume_free(
	 &volume,
	 NULL );

on_error_libbfio:
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	return( 0 );
}

} /* extern "C" */
