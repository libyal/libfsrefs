/*
 * Tools getopt functions test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsrefs_test_macros.h"
#include "fsrefs_test_unused.h"

#include "../fsrefstools/fsrefstools_getopt.h"

/* Test options containing an option with an argument, an option without an argument,
 * an option without help text and a positional argument
 */
static const fsrefstools_option_t fsrefs_test_tools_getopt_options1[] = {
	{ 'a', "alpha", "The alpha option" },
	{ 'b', NULL, "The beta option" },
	{ 'c', "charlie", NULL },
	{ 0, "source", "The source volume" } };

static const fsrefstools_option_t fsrefs_test_tools_getopt_options2[] = {
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'f', "foxtrot_long_option_name", "The foxtrot option" },
	{ 'g', "golf_long_option_name", "The golf option" },
	{ 'h', NULL, "Shows this help" },
	{ 'H', NULL, "Shows the file system hierarchy" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 0, "source_volume_path_with_very_long_name", "The source volume to process" } };

static const system_character_t fsrefs_test_tools_getopt_expected_options[] = { 'a', ':', 'b', 0 };

/* Tests the fsrefstools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_getopt_wrapped_fprint(
     void )
{
	FILE *stream      = NULL;
	const char *text1 = "The text that is wrapped over multiple lines.";
	const char *text2 = "The text that is wrapped over multiple lines using a small maximum line length.";
	const char *text3 = "The text\nwith a newline\nand more words.";
	size_t length1    = 0;
	size_t length2    = 0;
	size_t length3    = 0;

	stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	length1 = narrow_string_length(
	           text1 );

	length2 = narrow_string_length(
	           text2 );

	length3 = narrow_string_length(
	           text3 );

	/* Test error cases
	 */
	fsrefstools_getopt_wrapped_fprint(
	 NULL,
	 80,
	 0,
	 "",
	 text1,
	 length1 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 0,
	 0,
	 "",
	 text1,
	 length1 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 80,
	 -1,
	 "",
	 text1,
	 length1 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 80,
	 80,
	 "",
	 text1,
	 length1 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 NULL,
	 0 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 NULL,
	 text1,
	 length1 );

	/* Test regular cases
	 */
	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 text1,
	 length1 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 20,
	 0,
	 "  ",
	 text2,
	 length2 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 20,
	 4,
	 "\t",
	 text2,
	 length2 );

	fsrefstools_getopt_wrapped_fprint(
	 stream,
	 20,
	 0,
	 "",
	 text3,
	 length3 );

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

/* Tests the fsrefstools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_getopt_usage_fprint(
     void )
{
	FILE *stream          = NULL;
	int number_of_options = 0;

	stream = tmpfile();

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	number_of_options = (int) ( sizeof( fsrefs_test_tools_getopt_options1 ) / sizeof( fsrefstools_option_t ) );

	/* Test error cases
	 */
	fsrefstools_getopt_usage_fprint(
	 NULL,
	 "fsrefstest",
	 "The description of the test program.",
	 fsrefs_test_tools_getopt_options1,
	 number_of_options );

	fsrefstools_getopt_usage_fprint(
	 stream,
	 NULL,
	 "The description of the test program.",
	 fsrefs_test_tools_getopt_options1,
	 number_of_options );

	fsrefstools_getopt_usage_fprint(
	 stream,
	 "fsrefstest",
	 "The description of the test program.",
	 NULL,
	 0 );

	/* Test regular cases
	 */
	fsrefstools_getopt_usage_fprint(
	 stream,
	 "fsrefstest",
	 NULL,
	 fsrefs_test_tools_getopt_options1,
	 number_of_options );

	fsrefstools_getopt_usage_fprint(
	 stream,
	 "fsrefstest",
	 "The description of the test program.",
	 fsrefs_test_tools_getopt_options1,
	 number_of_options );

	fsrefstools_getopt_usage_fprint(
	 stream,
	 "fsrefstest",
	 "The description of the test program.",
	 fsrefs_test_tools_getopt_options1,
	 0 );

	number_of_options = (int) ( sizeof( fsrefs_test_tools_getopt_options2 ) / sizeof( fsrefstools_option_t ) );

	fsrefstools_getopt_usage_fprint(
	 stream,
	 "fsrefstest",
	 "The description of the test program.",
	 fsrefs_test_tools_getopt_options2,
	 number_of_options );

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

/* Tests the fsrefstools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	int number_of_options = 0;
	int result            = 0;

	number_of_options = (int) ( sizeof( fsrefs_test_tools_getopt_options1 ) / sizeof( fsrefstools_option_t ) );

	/* Test error cases
	 */
	result = fsrefstools_getopt_get_options_string(
	          NULL,
	          0,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsrefstools_getopt_get_options_string(
	          fsrefs_test_tools_getopt_options1,
	          number_of_options,
	          NULL,
	          0 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsrefstools_getopt_get_options_string(
	          fsrefs_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          0 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsrefstools_getopt_get_options_string(
	          fsrefs_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          1 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsrefstools_getopt_get_options_string(
	          fsrefs_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          2 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsrefstools_getopt_get_options_string(
	          fsrefs_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          3 );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test regular cases
	 */
	result = fsrefstools_getopt_get_options_string(
	          fsrefs_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          options_string,
	          fsrefs_test_tools_getopt_expected_options,
	          sizeof( fsrefs_test_tools_getopt_expected_options ) );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fsrefstools_getopt_get_options_string(
	          fsrefs_test_tools_getopt_options1,
	          0,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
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
	 "fsrefstools_getopt_wrapped_fprint",
	 fsrefs_test_tools_getopt_wrapped_fprint );

	FSREFS_TEST_RUN(
	 "fsrefstools_getopt_usage_fprint",
	 fsrefs_test_tools_getopt_usage_fprint );

	FSREFS_TEST_RUN(
	 "fsrefstools_getopt_get_options_string",
	 fsrefs_test_tools_getopt_get_options_string );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
