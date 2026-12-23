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
#include <Engine/Graph/Connection.h>
#include <Engine/Graph/Node.h>

using namespace Core;

// Test Connection default construction
class TestConnectionDefaultConstruction : public TestCase
{
public:
	TestConnectionDefaultConstruction() : TestCase("Connection default construction") {}

	bool Run() override
	{
		Connection* conn = new Connection();

		// Default construction should succeed
		bool passed = (conn != nullptr);

		// Source and target should be null
		passed = passed && (conn->GetSourceNode() == nullptr);
		passed = passed && (conn->GetTargetNode() == nullptr);

		delete conn;

		mPassed = passed;
		return passed;
	}
};

// Test Connection GetType
class TestConnectionGetType : public TestCase
{
public:
	TestConnectionGetType() : TestCase("Connection GetType") {}

	bool Run() override
	{
		Connection conn;

		bool passed = (conn.GetType() == Connection::TYPE_ID);
		passed = passed && (conn.GetBaseType() == Connection::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test Connection GetReadableType
class TestConnectionGetReadableType : public TestCase
{
public:
	TestConnectionGetReadableType() : TestCase("Connection GetReadableType") {}

	bool Run() override
	{
		Connection conn;

		bool passed = (strcmp(conn.GetReadableType(), "Connection") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Connection SetSourcePort/GetSourcePort
class TestConnectionSourcePort : public TestCase
{
public:
	TestConnectionSourcePort() : TestCase("Connection SetSourcePort/GetSourcePort") {}

	bool Run() override
	{
		Connection conn;
		conn.SetSourcePort(5);

		bool passed = (conn.GetSourcePort() == 5);

		mPassed = passed;
		return passed;
	}
};

// Test Connection SetTargetPort/GetTargetPort
class TestConnectionTargetPort : public TestCase
{
public:
	TestConnectionTargetPort() : TestCase("Connection SetTargetPort/GetTargetPort") {}

	bool Run() override
	{
		Connection conn;
		conn.SetTargetPort(10);

		bool passed = (conn.GetTargetPort() == 10);

		mPassed = passed;
		return passed;
	}
};

// Test Connection IsValid with null nodes
class TestConnectionIsValidNullNodes : public TestCase
{
public:
	TestConnectionIsValidNullNodes() : TestCase("Connection IsValid with null nodes") {}

	bool Run() override
	{
		Connection conn;

		// With null nodes, connection should be invalid
		bool passed = !conn.IsValid();

		mPassed = passed;
		return passed;
	}
};

// Test Connection Clone
class TestConnectionClone : public TestCase
{
public:
	TestConnectionClone() : TestCase("Connection Clone") {}

	bool Run() override
	{
		Connection conn;
		conn.SetSourcePort(3);
		conn.SetTargetPort(7);

		GraphObject* cloned = conn.Clone(nullptr);

		bool passed = (cloned != nullptr);
		// Clone is a new Connection
		passed = passed && (cloned->GetType() == Connection::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test Connection GetTypeUuid
class TestConnectionGetTypeUuid : public TestCase
{
public:
	TestConnectionGetTypeUuid() : TestCase("Connection GetTypeUuid") {}

	bool Run() override
	{
		Connection conn;

		// Should have a valid UUID string
		const char* uuid = conn.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Connection port values after construction
class TestConnectionDefaultPorts : public TestCase
{
public:
	TestConnectionDefaultPorts() : TestCase("Connection default port values") {}

	bool Run() override
	{
		Connection conn;

		// Default ports should be CORE_INVALIDINDEX16 (0xFFFF)
		bool passed = (conn.GetSourcePort() == CORE_INVALIDINDEX16);
		passed = passed && (conn.GetTargetPort() == CORE_INVALIDINDEX16);

		mPassed = passed;
		return passed;
	}
};

// Test Connection multiple port changes
class TestConnectionMultiplePortChanges : public TestCase
{
public:
	TestConnectionMultiplePortChanges() : TestCase("Connection multiple port changes") {}

	bool Run() override
	{
		Connection conn;

		conn.SetSourcePort(1);
		conn.SetTargetPort(2);
		conn.SetSourcePort(3);
		conn.SetTargetPort(4);

		bool passed = (conn.GetSourcePort() == 3);
		passed = passed && (conn.GetTargetPort() == 4);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ConnectionTest : public Test
{
public:
	ConnectionTest() : Test("Graph::Connection Tests") {}

	void Setup() override
	{
		AddTest(*new TestConnectionDefaultConstruction());
		AddTest(*new TestConnectionGetType());
		AddTest(*new TestConnectionGetReadableType());
		AddTest(*new TestConnectionSourcePort());
		AddTest(*new TestConnectionTargetPort());
		AddTest(*new TestConnectionIsValidNullNodes());
		AddTest(*new TestConnectionClone());
		AddTest(*new TestConnectionGetTypeUuid());
		AddTest(*new TestConnectionDefaultPorts());
		AddTest(*new TestConnectionMultiplePortChanges());
	}
};

Test* GetConnectionTest()
{
	static ConnectionTest test;
	return &test;
}
