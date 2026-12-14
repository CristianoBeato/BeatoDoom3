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

typedef struct SDL_Thread SDL_Thread;
typedef void (SDLCALL *ThreadFunctionPoint_t) (void *in_Data);

class crThread
{
private:
	crThread( void );
	virtual ~crThread( void ) {};

	void			Create( const char *in_Name, const int64_t in_Stacksize );
	int				Exit( const bool in_Wait );
	bool			IsCurrentThread( void ) const;

	/// @brief Thread execution function 
	virtual void	Run( void ) {}
	virtual void	NotifyExit( void ) {}
	virtual bool	PendingExit( void ){ return m_pendingExit; };

private:
	volatile bool	m_pendingExit;
	SDL_Thread*		m_threadHandle;
	uint64_t		m_threadID;
	static SDLCALL int ThreadEntryPoint( void* in_ClassPtr );
};

class crWorkerThread
{
private:

public:
	crWorkerThread( void );
	~crWorkerThread( void );
};

