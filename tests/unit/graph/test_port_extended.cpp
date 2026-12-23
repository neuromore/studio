/****************************************************************************
**
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** This file may be used under the terms of the neuromore
** Public License version 1 as published by neuromore co with exceptions as
** appearing in the file neuromore-class-exception.md included in the
** packaging of this file. Please review the following information to
** ensure the neuromore Public License requirements will be met:
** https://neuromore.com/npl
**
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Graph/Port.h>
#include <Engine/Core/AttributeFloat.h>
#include <Engine/Core/AttributeInt32.h>
#include <Engine/Core/AttributeBool.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test InputPort with various name lengths
class TestInputPortNameLengths : public TestCase
{
public:
	TestInputPortNameLengths() : TestCase("InputPort name lengths") {}

	bool Run() override
	{
		bool passed = true;

		// Empty name
		InputPort port1;
		port1.SetName("");
		passed = passed && (strlen(port1.GetName()) == 0);

		// Single character
		InputPort port2;
		port2.SetName("X");
		passed = passed && (strcmp(port2.GetName(), "X") == 0);

		// Long name
		InputPort port3;
		port3.SetName("This_Is_A_Very_Long_Port_Name_For_Testing");
		passed = passed && (strcmp(port3.GetName(), "This_Is_A_Very_Long_Port_Name_For_Testing") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OutputPort with various name lengths
class TestOutputPortNameLengths : public TestCase
{
public:
	TestOutputPortNameLengths() : TestCase("OutputPort name lengths") {}

	bool Run() override
	{
		bool passed = true;

		OutputPort port1;
		port1.SetName("Out");
		passed = passed && (strcmp(port1.GetName(), "Out") == 0);

		OutputPort port2;
		port2.SetName("LongerOutputName");
		passed = passed && (strcmp(port2.GetName(), "LongerOutputName") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port internal name variations
class TestPortInternalNameVariations : public TestCase
{
public:
	TestPortInternalNameVariations() : TestCase("Port internal name variations") {}

	bool Run() override
	{
		InputPort port;
		bool passed = true;

		// Underscore style
		port.SetInternalName("input_value");
		passed = passed && (strcmp(port.GetInternalName(), "input_value") == 0);

		// CamelCase style
		port.SetInternalName("inputValue");
		passed = passed && (strcmp(port.GetInternalName(), "inputValue") == 0);

		// With numbers
		port.SetInternalName("input_123");
		passed = passed && (strcmp(port.GetInternalName(), "input_123") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port ID range
class TestPortIdRange : public TestCase
{
public:
	TestPortIdRange() : TestCase("Port ID range") {}

	bool Run() override
	{
		InputPort port;
		bool passed = true;

		port.SetPortId(0);
		passed = passed && (port.GetPortId() == 0);

		port.SetPortId(1);
		passed = passed && (port.GetPortId() == 1);

		port.SetPortId(100);
		passed = passed && (port.GetPortId() == 100);

		port.SetPortId(255);
		passed = passed && (port.GetPortId() == 255);

		mPassed = passed;
		return passed;
	}
};

// Test Port visibility toggle
class TestPortVisibilityToggle : public TestCase
{
public:
	TestPortVisibilityToggle() : TestCase("Port visibility toggle") {}

	bool Run() override
	{
		OutputPort port;
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			port.SetVisible(false);
			if (port.IsVisible())
				passed = false;
			port.SetVisible(true);
			if (!port.IsVisible())
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Port Setup with different types
class TestPortSetupTypes : public TestCase
{
public:
	TestPortSetupTypes() : TestCase("Port Setup with different types") {}

	bool Run() override
	{
		bool passed = true;

		// Float type
		InputPort port1;
		port1.Setup("FloatPort", "float_port", AttributeFloat::TYPE_ID, 0);
		passed = passed && (strcmp(port1.GetName(), "FloatPort") == 0);

		// Int32 type
		InputPort port2;
		port2.Setup("IntPort", "int_port", AttributeInt32::TYPE_ID, 1);
		passed = passed && (port2.GetPortId() == 1);

		// Bool type
		InputPort port3;
		port3.Setup("BoolPort", "bool_port", AttributeBool::TYPE_ID, 2);
		passed = passed && (port3.GetPortId() == 2);

		mPassed = passed;
		return passed;
	}
};

// Test multiple ports with sequential IDs
class TestMultiplePortsSequentialIds : public TestCase
{
public:
	TestMultiplePortsSequentialIds() : TestCase("Multiple ports sequential IDs") {}

	bool Run() override
	{
		const int NUM_PORTS = 10;
		InputPort ports[NUM_PORTS];
		bool passed = true;

		for (int i = 0; i < NUM_PORTS; i++)
		{
			ports[i].SetPortId(i);
		}

		for (int i = 0; i < NUM_PORTS; i++)
		{
			if (ports[i].GetPortId() != (uint32)i)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Port Clear multiple times
class TestPortClearMultiple : public TestCase
{
public:
	TestPortClearMultiple() : TestCase("Port Clear multiple times") {}

	bool Run() override
	{
		InputPort port;
		port.SetupAsNumber("Test", "test", 0);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			port.Clear();
			if (port.HasConnection())
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Port GetValue unconnected
class TestPortGetValueUnconnected : public TestCase
{
public:
	TestPortGetValueUnconnected() : TestCase("Port GetValue unconnected") {}

	bool Run() override
	{
		InputPort port;
		port.SetupAsNumber("Value", "value", 0);

		// Multiple reads from unconnected port
		bool passed = true;
		for (int i = 0; i < 5; i++)
		{
			float value = port.GetValue();
			if (Math::AbsD(value) > 0.001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Port name and internal name different
class TestPortNameInternalNameDifferent : public TestCase
{
public:
	TestPortNameInternalNameDifferent() : TestCase("Port name and internal name different") {}

	bool Run() override
	{
		InputPort port;
		port.SetName("Display Name");
		port.SetInternalName("internal_name");

		bool passed = (strcmp(port.GetName(), "Display Name") == 0);
		passed = passed && (strcmp(port.GetInternalName(), "internal_name") == 0);
		passed = passed && (strcmp(port.GetName(), port.GetInternalName()) != 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port rapid setup changes
class TestPortRapidSetupChanges : public TestCase
{
public:
	TestPortRapidSetupChanges() : TestCase("Port rapid setup changes") {}

	bool Run() override
	{
		InputPort port;
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			char name[32], internal[32];
			snprintf(name, sizeof(name), "Port_%d", i);
			snprintf(internal, sizeof(internal), "port_%d", i);
			port.Setup(name, internal, AttributeFloat::TYPE_ID, i);

			if (port.GetPortId() != (uint32)i)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test OutputPort visibility default
class TestOutputPortVisibilityDefault : public TestCase
{
public:
	TestOutputPortVisibilityDefault() : TestCase("OutputPort visibility default") {}

	bool Run() override
	{
		OutputPort port;

		// Default should be visible
		bool passed = port.IsVisible();

		mPassed = passed;
		return passed;
	}
};

// Test Port GetNumConnection empty
class TestPortGetNumConnectionEmpty : public TestCase
{
public:
	TestPortGetNumConnectionEmpty() : TestCase("Port GetNumConnection empty") {}

	bool Run() override
	{
		InputPort iport;
		OutputPort oport;

		bool passed = (iport.GetNumConnection() == 0);
		passed = passed && (oport.GetNumConnection() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port HasConnection empty
class TestPortHasConnectionEmpty : public TestCase
{
public:
	TestPortHasConnectionEmpty() : TestCase("Port HasConnection empty") {}

	bool Run() override
	{
		InputPort iport;
		OutputPort oport;

		bool passed = !iport.HasConnection();
		passed = passed && !oport.HasConnection();

		mPassed = passed;
		return passed;
	}
};

// Test Port SetupAsNumber variations
class TestPortSetupAsNumberVariations : public TestCase
{
public:
	TestPortSetupAsNumberVariations() : TestCase("Port SetupAsNumber variations") {}

	bool Run() override
	{
		bool passed = true;

		// Test with different port IDs
		for (int i = 0; i < 5; i++)
		{
			InputPort port;
			char name[32], internal[32];
			snprintf(name, sizeof(name), "Value%d", i);
			snprintf(internal, sizeof(internal), "value%d", i);
			port.SetupAsNumber(name, internal, i);

			if (port.GetPortId() != (uint32)i)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class PortExtendedTest : public Test
{
public:
	PortExtendedTest() : Test("Graph::Port Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestInputPortNameLengths());
		AddTest(*new TestOutputPortNameLengths());
		AddTest(*new TestPortInternalNameVariations());
		AddTest(*new TestPortIdRange());
		AddTest(*new TestPortVisibilityToggle());
		AddTest(*new TestPortSetupTypes());
		AddTest(*new TestMultiplePortsSequentialIds());
		AddTest(*new TestPortClearMultiple());
		AddTest(*new TestPortGetValueUnconnected());
		AddTest(*new TestPortNameInternalNameDifferent());
		AddTest(*new TestPortRapidSetupChanges());
		AddTest(*new TestOutputPortVisibilityDefault());
		AddTest(*new TestPortGetNumConnectionEmpty());
		AddTest(*new TestPortHasConnectionEmpty());
		AddTest(*new TestPortSetupAsNumberVariations());
	}
};

Test* GetPortExtendedTest()
{
	static PortExtendedTest test;
	return &test;
}
