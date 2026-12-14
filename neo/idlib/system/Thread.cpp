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
#include "Thread.hpp"

#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_thread.h>

crThread::crThread( void ) :
	m_pendingExit( true ),
	m_threadHandle( nullptr )
{
}

void crThread::Create( const char *in_Name, const int64_t in_Stacksize )
{
	SDL_PropertiesID threadPropertires = SDL_CreateProperties();

	/// Store thread properties
	SDL_SetStringProperty( threadPropertires, SDL_PROP_THREAD_CREATE_NAME_STRING, in_Name );
	SDL_SetPointerProperty( threadPropertires, SDL_PROP_THREAD_CREATE_USERDATA_POINTER, reinterpret_cast<void*>( this ) );
	SDL_SetPointerProperty( threadPropertires, SDL_PROP_THREAD_CREATE_ENTRY_FUNCTION_POINTER, &ThreadEntryPoint );
	SDL_SetNumberProperty( threadPropertires, SDL_PROP_THREAD_CREATE_STACKSIZE_NUMBER, in_Stacksize );

	/// Create thread handle
	m_threadHandle = SDL_CreateThreadWithProperties( threadPropertires );
    if( !m_threadHandle )
		throw std::runtime_error( SDL_GetError() );

	/// Retrieve thread id
	m_threadID = SDL_GetThreadID( m_threadHandle );

	/// Release creation properties
	SDL_DestroyProperties( threadPropertires );
}

int crThread::Exit(const bool in_Wait)
{
	int result = 0;	
	
	///
	NotifyExit();

	SDL_WaitThread( m_threadHandle, &result );
	m_pendingExit = false;
	return result;
}

bool crThread::IsCurrentThread(void) const
{
	uint64_t current_thread_id = SDL_GetCurrentThreadID();
    return current_thread_id == m_threadID;
}

SDLCALL int crThread::ThreadEntryPoint(void *in_ClassPtr)
{
	crThread* thread_pointer = static_cast<crThread*>( in_ClassPtr );
	thread_pointer->Run();
    return EXIT_SUCCESS;
}


crWorkerThread::crWorkerThread( void ) : m_pendingWork( nullptr )
{
}

crWorkerThread::~crWorkerThread( void )
{
}
