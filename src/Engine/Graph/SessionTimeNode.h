/****************************************************************************
**
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** Commercial License Usage
** Licensees holding valid commercial neuromore licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and neuromore. For licensing terms
** and conditions see https://neuromore.com/licensing. For further
** information use the contact form at https://neuromore.com/contact.
**
** neuromore Public License Usage
** Alternatively, this file may be used under the terms of the neuromore
** Public License version 1 as published by neuromore co with exceptions as 
** appearing in the file neuromore-class-exception.md included in the 
** packaging of this file. Please review the following information to 
** ensure the neuromore Public License requirements will be met: 
** https://neuromore.com/npl
**
****************************************************************************/

#ifndef __NEUROMORE_SESSIONTIMENODE_H
#define __NEUROMORE_SESSIONTIMENODE_H

// include the required headers
#include "../Config.h"
#include "../Core/StandardHeaders.h"
#include "../DSP/ClockGenerator.h"
#include "InputNode.h"


class ENGINE_API SessionTimeNode : public InputNode
{
	public:
		enum { TYPE_ID = 0x0011 };
		static const char* Uuid () { return "36de4c1e-bb6b-11e4-8dfc-aa07a5b093db"; }
		
		enum { OUTPUTPORT_VALUE = 0 };
		
		enum 
		{ 
			ATTRIB_UNIT = NUM_INPUTNODEATTRIBUTES,
			ATTRIB_SAMPLERATE
		};

		// available time units
		enum ETimeUnit
		{
			UNIT_MILLISECONDS		= 0,
			UNIT_SECONDS			= 1,
			UNIT_MINUTES			= 2,
			UNIT_HOURS				= 3,
			UNIT_NUM				= 4
		};
		static const char* GetTimeUnitString(ETimeUnit unit);
		static const char* GetTimeUnitStringShort(ETimeUnit unit);

		// constructor & destructor
		SessionTimeNode(Graph* graph);
		~SessionTimeNode();

		// initialize & update
		void Init() override;
		void Reset() override;
		void ReInit(const Core::Time& elapsed, const Core::Time& delta) override;
		void Start(const Core::Time& elapsed) override;
		void Update(const Core::Time& elapsed, const Core::Time& delta) override;

		void OnAttributesChanged() override;

		// node information & helpers
		Core::Color GetColor() const override									{ return Core::RGBA(25,125, 53); }
		uint32 GetType() const override											{ return TYPE_ID; }
		const char* GetTypeUuid() const override final							{ return Uuid(); }
		const char* GetReadableType() const override							{ return "Session Time"; }
		const char* GetRuleName() const override final							{ return "NODE_SessionTime"; }
		uint32 GetPaletteCategory() const override								{ return CATEGORY_INPUT; }
		GraphObject* Clone(Graph* graph) override								{ SessionTimeNode* clone = new SessionTimeNode(graph); return clone; }
		
		bool IsDeprecated() const override										{ return true; }

		uint32 GetNumSensors() const override									{ return 1; }
		Sensor* GetSensor(uint32 index)  override								{ return &mSensor; }
	
		void GenerateSamples() override;

	private:
		Sensor			mSensor;	// holds output channel

		// Number of samples generated while the session was paused. The emitted time is the
		// sample counter minus this, so session time excludes pauses the same way
		// Session::GetElapsedTime() does, while the channel keeps producing samples at a
		// constant rate so nothing downstream starves.
		uint32			mNumPausedSamples = 0;
		ClockGenerator	mClock;		// for creating aequidistant samples
};


#endif
