/*
===========================================================================

Beato idTech 4 Source Code
Copyright (C) 1999-2011 id Software LLC, a ZeniMax Media company.
Copyright (C) 2016-2022 Cristiano B. Santos <cristianobeato_dm@hotmail.com>.

This file is part of the Beato idTech 4  GPL Source Code (?Beato idTech 4  Source Code?).

Beato idTech 4  Source Code is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Beato idTech 4  Source Code is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Beato idTech 4  Source Code.  If not, see <http://www.gnu.org/licenses/>.

===========================================================================
*/

#include "idlib/precompiled.h"
#include "Mutex.hpp"

#include <SDL3/SDL_mutex.h>

crMutex::crMutex( void ) : m_handle( nullptr )
{
	m_handle = SDL_CreateMutex();
}

crMutex::~crMutex( void )
{
	if ( m_handle != nullptr )
	{
		SDL_DestroyMutex( m_handle );
		m_handle = nullptr;
	}
}

void crMutex::Lock( void ) const
{
	assert( m_handle != nullptr );
	SDL_LockMutex( m_handle );
}

void crMutex::Unlock( void ) const
{	
	assert( m_handle != nullptr );
	SDL_UnlockMutex( m_handle );
}

crCondition::crCondition( void ) : m_handle( nullptr )
{
	m_handle = SDL_CreateCondition();
}

crCondition::~crCondition( void )
{
	if ( m_handle != nullptr )
	{
		SDL_DestroyCondition( m_handle );
		m_handle = nullptr;
	}
}

// Unlock one thread
void crCondition::Signal( void ) const
{
	assert( m_handle != nullptr );
	SDL_SignalCondition( m_handle );
}

// Unlock all thread waiting for the signal
void crCondition::SignalAll( void ) const
{
	assert( m_handle != nullptr );
	SDL_BroadcastCondition( m_handle );
}

// Lock the current thread execution
void crCondition::Wait( const crMutex * in_Lock, const uint32_t in_Timeout ) const
{
	assert( in_Lock != nullptr && m_handle != nullptr );
	
	crScopeLock inPlace( in_Lock );
	
	if ( in_Timeout > 0)
		SDL_WaitConditionTimeout( m_handle, in_Lock->m_handle, in_Timeout );
	else
		SDL_WaitCondition( m_handle, in_Lock->m_handle );
}

crSemaphore::crSemaphore( void ) : m_handle(nullptr)
{
	m_handle = SDL_CreateSemaphore( 1 );
}

crSemaphore::~crSemaphore( void )
{
	if ( m_handle != nullptr )
	{
		SDL_DestroySemaphore( m_handle );
		m_handle = nullptr;
	}
}

void crSemaphore::Wait( const uint32_t in_Timeout ) const
{
	assert( m_handle != nullptr );
	if ( in_Timeout > 0)
		SDL_WaitSemaphoreTimeout( m_handle, in_Timeout );	
	else
		SDL_WaitSemaphore( m_handle );
}

void crSemaphore::Trigger( void )
{
	assert( m_handle != nullptr );
	SDL_SignalSemaphore( m_handle );
}
