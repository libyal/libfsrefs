/*
 * Library block_tree_node type test program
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

#include "fsrefs_test_libcerror.h"
#include "fsrefs_test_libfsrefs.h"
#include "fsrefs_test_macros.h"
#include "fsrefs_test_memory.h"
#include "fsrefs_test_unused.h"

#include "../libfsrefs/libfsrefs_block_tree_node.h"

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

/* Tests the libfsrefs_block_tree_node_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_block_tree_node_initialize(
     void )
{
	libcerror_error_t *error                     = NULL;
	libfsrefs_block_tree_node_t *block_tree_node = NULL;
	int result                                   = 0;

#if defined( HAVE_FSREFS_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 1;
	int number_of_memset_fail_tests              = 1;
	int test_number                              = 0;
#endif

	/* Test block_tree_node initialization
	 */
	result = libfsrefs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsrefs_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsrefs_block_tree_node_initialize(
	          NULL,
	          0,
	          1024,
	          256,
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

	block_tree_node = (libfsrefs_block_tree_node_t *) 0x12345678UL;

	result = libfsrefs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	block_tree_node = NULL;

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_initialize(
	          &block_tree_node,
	          -1,
	          1024,
	          256,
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

	result = libfsrefs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          0,
	          256,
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

	result = libfsrefs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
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

#if defined( HAVE_FSREFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsrefs_block_tree_node_initialize with malloc failing
		 */
		fsrefs_test_malloc_attempts_before_fail = test_number;

		result = libfsrefs_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( fsrefs_test_malloc_attempts_before_fail != -1 )
		{
			fsrefs_test_malloc_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libfsrefs_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
		/* Test libfsrefs_block_tree_node_initialize with memset failing
		 */
		fsrefs_test_memset_attempts_before_fail = test_number;

		result = libfsrefs_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( fsrefs_test_memset_attempts_before_fail != -1 )
		{
			fsrefs_test_memset_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libfsrefs_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
	if( block_tree_node != NULL )
	{
		libfsrefs_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Dummy free function that fails for testing
 * Returns -1
 */
int fsrefs_test_block_tree_node_free_fail_function(
     intptr_t **value FSREFS_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FSREFS_TEST_ATTRIBUTE_UNUSED )
{
	FSREFS_TEST_UNREFERENCED_PARAMETER( value )
	FSREFS_TEST_UNREFERENCED_PARAMETER( error )

	return( -1 );
}

/* Tests the libfsrefs_block_tree_node_free function
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_block_tree_node_free(
     void )
{
	libcerror_error_t *error                 = NULL;
	libfsrefs_block_tree_node_t *branch_node = NULL;
	libfsrefs_block_tree_node_t *leaf_node   = NULL;
	int result                               = 0;

	/* Test error cases
	 */
	result = libfsrefs_block_tree_node_free(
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

	/* Test leaf node free with failing value_free_function
	 */
	result = libfsrefs_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          1024,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          0,
	          (libfsrefs_block_descriptor_t *) 0x12345678UL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_free(
	          &leaf_node,
	          &fsrefs_test_block_tree_node_free_fail_function,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "leaf_node",
	 leaf_node );

	FSREFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test branch node free with failing sub-node value_free_function
	 */
	result = libfsrefs_block_tree_node_initialize(
	          &branch_node,
	          0,
	          1024 * 1024,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          1024,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          0,
	          (libfsrefs_block_descriptor_t *) 0x12345678UL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          0,
	          leaf_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	leaf_node = NULL;

	result = libfsrefs_block_tree_node_free(
	          &branch_node,
	          &fsrefs_test_block_tree_node_free_fail_function,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSREFS_TEST_ASSERT_IS_NULL(
	 "branch_node",
	 branch_node );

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
	if( branch_node != NULL )
	{
		libfsrefs_block_tree_node_free(
		 &branch_node,
		 NULL,
		 NULL );
	}
	if( leaf_node != NULL )
	{
		libfsrefs_block_tree_node_free(
		 &leaf_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the sub-node and leaf-value accessor functions
 * Returns 1 if successful or 0 if not
 */
int fsrefs_test_block_tree_node_accessors(
     void )
{
	libcerror_error_t *error                        = NULL;
	libfsrefs_block_descriptor_t *block_descriptor  = NULL;
	libfsrefs_block_tree_node_t *branch_node        = NULL;
	libfsrefs_block_tree_node_t *leaf_node          = NULL;
	libfsrefs_block_tree_node_t *retrieved_sub_node = NULL;
	off64_t block_offset                            = 0;
	int result                                      = 0;

	/* Initialize branch node (size > 256 * leaf_value_size) and leaf node
	 */
	result = libfsrefs_block_tree_node_initialize(
	          &branch_node,
	          0,
	          1024 * 1024,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          1024,
	          256,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set/get sub_node_at_offset regular cases
	 */
	result = libfsrefs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          0,
	          leaf_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          0,
	          &retrieved_sub_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INTPTR(
	 "retrieved_sub_node",
	 (intptr_t) retrieved_sub_node,
	 (intptr_t) leaf_node );

	/* Test get/set sub_node_at_offset error cases
	 */
	result = libfsrefs_block_tree_node_get_sub_node_at_offset(
	          NULL,
	          0,
	          &retrieved_sub_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_sub_node_at_offset(
	          leaf_node,
	          0,
	          &retrieved_sub_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          -1,
	          &retrieved_sub_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          1024 * 1024,
	          &retrieved_sub_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_sub_node_at_offset(
	          NULL,
	          0,
	          leaf_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_sub_node_at_offset(
	          leaf_node,
	          0,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          -1,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set/get leaf_value_at_offset regular cases
	 */
	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          256,
	          (libfsrefs_block_descriptor_t *) 0x12345678UL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsrefs_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          260,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSREFS_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 4 );

	/* Test get/set leaf_value_at_offset error cases
	 */
	result = libfsrefs_block_tree_node_get_leaf_value_at_offset(
	          NULL,
	          0,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_leaf_value_at_offset(
	          branch_node,
	          0,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          -1,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          0,
	          &block_descriptor,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          NULL,
	          0,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          branch_node,
	          0,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          -1,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test out-of-bounds sub node index and array index failures
	 */
	branch_node->end_offset = ( (off64_t) INT32_MAX + 2 ) * branch_node->sub_node_size;

	result = libfsrefs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          ( (off64_t) INT32_MAX + 1 ) * branch_node->sub_node_size,
	          &retrieved_sub_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          256 * branch_node->sub_node_size,
	          &retrieved_sub_node,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          ( (off64_t) INT32_MAX + 1 ) * branch_node->sub_node_size,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          256 * branch_node->sub_node_size,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	branch_node->end_offset = 1024 * 1024;

	/* Test out-of-bounds leaf value index and array index failures
	 */
	leaf_node->end_offset = ( (off64_t) INT32_MAX + 2 ) * leaf_node->sub_node_size;

	result = libfsrefs_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          ( (off64_t) INT32_MAX + 1 ) * leaf_node->sub_node_size,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          256 * leaf_node->sub_node_size,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          ( (off64_t) INT32_MAX + 1 ) * leaf_node->sub_node_size,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsrefs_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          256 * leaf_node->sub_node_size,
	          NULL,
	          &error );

	FSREFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	leaf_node->end_offset = 1024;

	/* Clean up (branch_node frees leaf_node since it owns it)
	 */
	leaf_node = NULL;

	result = libfsrefs_block_tree_node_free(
	          &branch_node,
	          NULL,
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
	if( branch_node != NULL )
	{
		libfsrefs_block_tree_node_free(
		 &branch_node,
		 NULL,
		 NULL );
	}
	else if( leaf_node != NULL )
	{
		libfsrefs_block_tree_node_free(
		 &leaf_node,
		 NULL,
		 NULL );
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
	FSREFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSREFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

	FSREFS_TEST_RUN(
	 "libfsrefs_block_tree_node_initialize",
	 fsrefs_test_block_tree_node_initialize );

	FSREFS_TEST_RUN(
	 "libfsrefs_block_tree_node_free",
	 fsrefs_test_block_tree_node_free );

	FSREFS_TEST_RUN(
	 "libfsrefs_block_tree_node_accessors",
	 fsrefs_test_block_tree_node_accessors );

#endif /* defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSREFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

