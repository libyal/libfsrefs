/*
 * Read/Write lock functions for testing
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

#include <errno.h>

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )
#include <pthread.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FSREFS_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( FSREFS_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FSREFS_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "fsrefs_test_rwlock.h"

#if defined( HAVE_FSREFS_TEST_RWLOCK_HOOK )

static int (*fsrefs_test_real_pthread_rwlock_init)(pthread_rwlock_t *, const pthread_rwlockattr_t *) = NULL;
int fsrefs_test_pthread_rwlock_init_attempts_before_fail                                              = -1;

/* Custom pthread_rwlock_init for testing error cases
 * Returns 0 if successful or an error code on error
 */
int pthread_rwlock_init(
     pthread_rwlock_t *rwlock,
     const pthread_rwlockattr_t *attr )
{
	int result = 0;

	if( fsrefs_test_real_pthread_rwlock_init == NULL )
	{
		fsrefs_test_real_pthread_rwlock_init = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_init" );

		if( fsrefs_test_real_pthread_rwlock_init == NULL )
		{
			return( EINVAL );
		}
	}
	if( fsrefs_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		fsrefs_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EAGAIN );
	}
	else if( fsrefs_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		fsrefs_test_pthread_rwlock_init_attempts_before_fail--;
	}
	result = fsrefs_test_real_pthread_rwlock_init(
	          rwlock,
	          attr );

	return( result );
}

static int (*fsrefs_test_real_pthread_rwlock_destroy)(pthread_rwlock_t *) = NULL;
int fsrefs_test_pthread_rwlock_destroy_attempts_before_fail               = -1;

/* Custom pthread_rwlock_destroy for testing error cases
 * Returns 0 if successful or an error code on error
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( fsrefs_test_real_pthread_rwlock_destroy == NULL )
	{
		fsrefs_test_real_pthread_rwlock_destroy = dlsym(
		                                           RTLD_NEXT,
		                                           "pthread_rwlock_destroy" );

		if( fsrefs_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EINVAL );
		}
	}
	result = fsrefs_test_real_pthread_rwlock_destroy(
	          rwlock );

	if( fsrefs_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		fsrefs_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( fsrefs_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		fsrefs_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( result );
}

static int (*fsrefs_test_real_pthread_rwlock_rdlock)(pthread_rwlock_t *) = NULL;
int fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail               = -1;

/* Custom pthread_rwlock_rdlock for testing error cases
 * Returns 0 if successful or an error code on error
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( fsrefs_test_real_pthread_rwlock_rdlock == NULL )
	{
		fsrefs_test_real_pthread_rwlock_rdlock = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_rwlock_rdlock" );

		if( fsrefs_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EAGAIN );
	}
	else if( fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		fsrefs_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	result = fsrefs_test_real_pthread_rwlock_rdlock(
	          rwlock );

	return( result );
}

static int (*fsrefs_test_real_pthread_rwlock_wrlock)(pthread_rwlock_t *) = NULL;
int fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail               = -1;

/* Custom pthread_rwlock_wrlock for testing error cases
 * Returns 0 if successful or an error code on error
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( fsrefs_test_real_pthread_rwlock_wrlock == NULL )
	{
		fsrefs_test_real_pthread_rwlock_wrlock = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_rwlock_wrlock" );

		if( fsrefs_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		fsrefs_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	result = fsrefs_test_real_pthread_rwlock_wrlock(
	          rwlock );

	return( result );
}

#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

static int (*fsrefs_test_real_pthread_rwlock_unlock)(pthread_rwlock_t *) = NULL;
int fsrefs_test_pthread_rwlock_unlock_attempts_before_fail               = -1;

/* Custom pthread_rwlock_unlock for testing error cases
 * Returns 0 if successful or an error code on error
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( fsrefs_test_real_pthread_rwlock_unlock == NULL )
	{
		fsrefs_test_real_pthread_rwlock_unlock = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_rwlock_unlock" );

		if( fsrefs_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EINVAL );
		}
	}
	result = fsrefs_test_real_pthread_rwlock_unlock(
	          rwlock );

	if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		return( EPERM );
	}
	else if( fsrefs_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		fsrefs_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( result );
}

#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

#endif /* defined( HAVE_FSREFS_TEST_RWLOCK_HOOK ) */
