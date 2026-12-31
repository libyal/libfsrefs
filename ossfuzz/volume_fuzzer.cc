/*
 * OSS-Fuzz target for libfsrefs volume type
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

/* Determines if a file contains a REFS volume signature using a Basic File IO (bfio) handle
 * Returns 1 if true, 0 if not or -1 on error
 */
LIBFSREFS_EXTERN \
int libfsrefs_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libfsrefs_error_t **error );

#endif /* !defined( LIBFSREFS_HAVE_BFIO ) */

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 32 ];

	libbfio_handle_t *file_io_handle       = NULL;
	libfsrefs_error_t *error               = NULL;
	libfsrefs_file_entry_t *root_directory = NULL;
	libfsrefs_volume_t *volume             = NULL;
	size32_t cluster_block_size            = 0;
	size_t utf8_string_size                = 0;
	size_t utf16_string_size               = 0;
	uint64_t serial_number                 = 0;
	uint16_t bytes_per_sector              = 0;
	uint8_t major_version                  = 0;
	uint8_t minor_version                  = 0;
	int result                             = 1;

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
	if( libfsrefs_check_volume_signature_file_io_handle(
	     file_io_handle,
	     NULL ) == -1 )
	{
		result = -1;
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
	     &error ) != 1 )
	{
		libfsrefs_error_free(
		 &error );

		goto on_error_libfsrefs;
	}
	if( libfsrefs_volume_get_bytes_per_sector(
	     volume,
	     &bytes_per_sector,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_cluster_block_size(
	     volume,
	     &cluster_block_size,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_utf8_name_size(
	     volume,
	     &utf8_string_size,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_utf8_name(
	     volume,
	     utf8_string,
	     64,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_utf16_name_size(
	     volume,
	     &utf16_string_size,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_utf16_name(
	     volume,
	     utf16_string,
	     32,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_version(
	     volume,
	     &major_version,
	     &minor_version,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_serial_number(
	     volume,
	     &serial_number,
	     NULL ) != 1 )
	{
		result = -1;
	}
	if( libfsrefs_volume_get_root_directory(
	     volume,
	     &root_directory,
	     NULL ) == 1 )
	{
		libfsrefs_file_entry_free(
		 &root_directory,
		 NULL );
	}
	/* Use the decoded values as a sink to keep them live
	 */
	if( ( result ^ (int) bytes_per_sector ^ (int) major_version ^ (int) minor_version ) != 0 )
	{
		/* No action required
		 */
	}
	libfsrefs_volume_signal_abort(
	 volume,
	 NULL );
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
