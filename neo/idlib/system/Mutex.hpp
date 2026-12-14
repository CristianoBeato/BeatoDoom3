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

#pragma once

typedef struct SDL_Mutex 		SDL_Mutex;
typedef struct SDL_Condition	SDL_Condition;	
typedef struct SDL_Semaphore	SDL_Semaphore;

class crMutex
{
public:
	crMutex( void );
	~crMutex( void );

	/// @brief lock a section acess 
	void Lock( void ) const;

	/// @brief release the lock 
	void Unlock( void ) const;

private:
	// Mutex pointer acess, for condition lock
	friend class 	crCondition;
	friend class 	crEvent;
	SDL_Mutex*	m_handle;

	// prevent object copy
	crMutex( const crMutex & s ) = delete;
	void operator=( const crMutex & s ) = delete;
};

class crScopeLock
{
public:
	ID_INLINE crScopeLock( const crMutex * in_Lock ) : m_lock( in_Lock )
	{
		if (m_lock)
			m_lock->Lock();
	}

	ID_INLINE ~crScopeLock( void )
	{
		if (m_lock)
			m_lock->Unlock();
	}

private:
	const crMutex* m_lock;
};

/// 
class crCondition
{
public:
	crCondition( void );
	~crCondition( void );

	/// @brief Unlock one waiting thread 
	void	Signal( void ) const;

	/// @brief Unlock all thread waiting for the signal
	void	SignalAll( void ) const;

	// Lock the current thread execution
	void	Wait( const crMutex * in_Lock, const uint32_t in_Timeout = 0 ) const;

private:
	friend class crEvent;
	class SDL_Condition*	m_handle;

	// prevent object copy
	crCondition( const crCondition & s ) = delete;
	void operator=( const crCondition & s ) = delete;
};

class crSemaphore
{
public:
	crSemaphore( void );
	~crSemaphore( void );
	void	Wait( const uint32_t in_Timeout = 0 ) const;
	void	Trigger( void );

private:
	SDL_Semaphore* 	m_handle;
	crSemaphore( const crSemaphore& ) = delete;
	crSemaphore operator = ( const crSemaphore& ) = delete;
};
