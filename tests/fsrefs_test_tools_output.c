/*
 * Tools output functions test program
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

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsrefs_test_function_hooks.h"
#include "fsrefs_test_libcerror.h"
#include "fsrefs_test_macros.h"
#include "fsrefs_test_unused.h"

#include "../fsrefstools/fsrefstools_output.h"

/* Tests the fsrefstools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( FSREFS_TEST_FUNCTION_HOOKS )
	int test_number          = 0;
#endif

	/* Test regular cases
	 */
	result = fsrefstools_output_initialize(
	          _IONBF,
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
	result = fsrefstools_output_initialize(
	          -1,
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

#if defined( FSREFS_TEST_FUNCTION_HOOKS )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		/* Test fsrefstools_output_initialize with setvbuf failing
		 */
		fsrefs_test_setvbuf_attempts_before_fail = test_number;

		result = fsrefstools_output_initialize(
		          _IONBF,
		          &error );

		if( fsrefs_test_setvbuf_attempts_before_fail != -1 )
		{
			fsrefs_test_setvbuf_attempts_before_fail = -1;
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
#endif /* defined( FSREFS_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the fsrefstools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test error cases
	 */
	fsrefstools_output_copyright_fprint(
	 NULL );

	/* Test regular cases
	 */
	stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	fsrefstools_output_copyright_fprint(
	 stream );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the fsrefstools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test error cases
	 */
	fsrefstools_output_version_fprint(
	 NULL,
	 "fsrefsinfo" );

	/* Test regular cases
	 */
	stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	fsrefstools_output_version_fprint(
	 stream,
	 NULL );

	fsrefstools_output_version_fprint(
	 stream,
	 "fsrefsinfo" );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the fsrefstools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test error cases
	 */
	fsrefstools_output_version_detailed_fprint(
	 NULL,
	 "fsrefsinfo" );

	/* Test regular cases
	 */
	stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	fsrefstools_output_version_detailed_fprint(
	 stream,
	 NULL );

	fsrefstools_output_version_detailed_fprint(
	 stream,
	 "fsrefsinfo" );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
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
	 "fsrefstools_output_initialize",
	 fsrefs_test_tools_output_initialize );

	FSREFS_TEST_RUN(
	 "fsrefstools_output_copyright_fprint",
	 fsrefs_test_tools_output_copyright_fprint );

	FSREFS_TEST_RUN(
	 "fsrefstools_output_version_fprint",
	 fsrefs_test_tools_output_version_fprint );

	FSREFS_TEST_RUN(
	 "fsrefstools_output_version_detailed_fprint",
	 fsrefs_test_tools_output_version_detailed_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
