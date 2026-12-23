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

using namespace Core;

// Test InputPort construction
class TestInputPortConstruction : public TestCase
{
public:
	TestInputPortConstruction() : TestCase("InputPort construction") {}

	bool Run() override
	{
		InputPort port;
		// Should create without crashing
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test OutputPort construction
class TestOutputPortConstruction : public TestCase
{
public:
	TestOutputPortConstruction() : TestCase("OutputPort construction") {}

	bool Run() override
	{
		OutputPort port;
		// Should create without crashing
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test Port SetName and GetName
class TestPortName : public TestCase
{
public:
	TestPortName() : TestCase("Port SetName/GetName") {}

	bool Run() override
	{
		InputPort port;
		port.SetName("TestPort");

		bool passed = (strcmp(port.GetName(), "TestPort") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port GetNameString
class TestPortNameString : public TestCase
{
public:
	TestPortNameString() : TestCase("Port GetNameString") {}

	bool Run() override
	{
		OutputPort port;
		port.SetName("Output");

		const String& nameStr = port.GetNameString();
		bool passed = nameStr.IsEqual("Output");

		mPassed = passed;
		return passed;
	}
};

// Test Port SetInternalName and GetInternalName
class TestPortInternalName : public TestCase
{
public:
	TestPortInternalName() : TestCase("Port SetInternalName/GetInternalName") {}

	bool Run() override
	{
		InputPort port;
		port.SetInternalName("internal_name");

		bool passed = (strcmp(port.GetInternalName(), "internal_name") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port SetPortId and GetPortId
class TestPortId : public TestCase
{
public:
	TestPortId() : TestCase("Port SetPortId/GetPortId") {}

	bool Run() override
	{
		InputPort port;
		port.SetPortId(42);

		bool passed = (port.GetPortId() == 42);

		mPassed = passed;
		return passed;
	}
};

// Test Port visibility
class TestPortVisibility : public TestCase
{
public:
	TestPortVisibility() : TestCase("Port visibility") {}

	bool Run() override
	{
		OutputPort port;

		// Default should be visible
		bool passed = port.IsVisible();

		port.SetVisible(false);
		passed = passed && !port.IsVisible();

		port.SetVisible(true);
		passed = passed && port.IsVisible();

		mPassed = passed;
		return passed;
	}
};

// Test Port HasConnection initially
class TestPortNoConnection : public TestCase
{
public:
	TestPortNoConnection() : TestCase("Port HasConnection initially false") {}

	bool Run() override
	{
		InputPort port;

		bool passed = !port.HasConnection();
		passed = passed && (port.GetNumConnection() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port Setup
class TestPortSetup : public TestCase
{
public:
	TestPortSetup() : TestCase("Port Setup") {}

	bool Run() override
	{
		InputPort port;
		port.Setup("Value", "value_internal", AttributeFloat::TYPE_ID, 0);

		bool passed = (strcmp(port.GetName(), "Value") == 0);
		passed = passed && (strcmp(port.GetInternalName(), "value_internal") == 0);
		passed = passed && (port.GetPortId() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Port SetupAsNumber
class TestPortSetupAsNumber : public TestCase
{
public:
	TestPortSetupAsNumber() : TestCase("Port SetupAsNumber") {}

	bool Run() override
	{
		InputPort port;
		port.SetupAsNumber("Amplitude", "amplitude", 1);

		bool passed = (strcmp(port.GetName(), "Amplitude") == 0);
		passed = passed && (port.GetPortId() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test Port GetValue with SetupAsNumber
class TestPortGetValue : public TestCase
{
public:
	TestPortGetValue() : TestCase("Port GetValue") {}

	bool Run() override
	{
		InputPort port;
		port.SetupAsNumber("Value", "value", 0);

		// Get the default value - should be 0 for unconnected port
		float value = port.GetValue();
		bool passed = (Math::AbsD(value) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Port Clear
class TestPortClear : public TestCase
{
public:
	TestPortClear() : TestCase("Port Clear") {}

	bool Run() override
	{
		InputPort port;
		port.SetupAsNumber("Test", "test", 0);

		port.Clear();

		// After clear, should have no connections
		bool passed = !port.HasConnection();

		mPassed = passed;
		return passed;
	}
};

// Main test class
class PortTest : public Test
{
public:
	PortTest() : Test("Graph::Port Tests") {}

	void Setup() override
	{
		AddTest(*new TestInputPortConstruction());
		AddTest(*new TestOutputPortConstruction());
		AddTest(*new TestPortName());
		AddTest(*new TestPortNameString());
		AddTest(*new TestPortInternalName());
		AddTest(*new TestPortId());
		AddTest(*new TestPortVisibility());
		AddTest(*new TestPortNoConnection());
		AddTest(*new TestPortSetup());
		AddTest(*new TestPortSetupAsNumber());
		AddTest(*new TestPortGetValue());
		AddTest(*new TestPortClear());
	}
};

Test* GetPortTest()
{
	static PortTest test;
	return &test;
}
