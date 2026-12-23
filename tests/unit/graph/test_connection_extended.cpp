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

// Test Connection construction
class TestConnectionConstruction : public TestCase
{
public:
	TestConnectionConstruction() : TestCase("Connection construction") {}

	bool Run() override
	{
		Connection* conn = new Connection();

		bool passed = (conn != nullptr);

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

		GraphObject* cloned = conn.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == Connection::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test Connection initial state
class TestConnectionInitialState : public TestCase
{
public:
	TestConnectionInitialState() : TestCase("Connection initial state") {}

	bool Run() override
	{
		Connection conn;

		// Initial state checks
		bool passed = (conn.GetSourceNode() == nullptr);
		passed = passed && (conn.GetTargetNode() == nullptr);
		passed = passed && (conn.GetSourcePort() == CORE_INVALIDINDEX16);
		passed = passed && (conn.GetTargetPort() == CORE_INVALIDINDEX16);

		mPassed = passed;
		return passed;
	}
};

// Test Connection SetSourcePort
class TestConnectionSetSourcePort : public TestCase
{
public:
	TestConnectionSetSourcePort() : TestCase("Connection SetSourcePort") {}

	bool Run() override
	{
		Connection conn;

		conn.SetSourcePort(0);
		bool passed = (conn.GetSourcePort() == 0);

		conn.SetSourcePort(5);
		passed = passed && (conn.GetSourcePort() == 5);

		conn.SetSourcePort(100);
		passed = passed && (conn.GetSourcePort() == 100);

		mPassed = passed;
		return passed;
	}
};

// Test Connection SetTargetPort
class TestConnectionSetTargetPort : public TestCase
{
public:
	TestConnectionSetTargetPort() : TestCase("Connection SetTargetPort") {}

	bool Run() override
	{
		Connection conn;

		conn.SetTargetPort(0);
		bool passed = (conn.GetTargetPort() == 0);

		conn.SetTargetPort(3);
		passed = passed && (conn.GetTargetPort() == 3);

		conn.SetTargetPort(50);
		passed = passed && (conn.GetTargetPort() == 50);

		mPassed = passed;
		return passed;
	}
};

// Test Connection port range
class TestConnectionPortRange : public TestCase
{
public:
	TestConnectionPortRange() : TestCase("Connection port range") {}

	bool Run() override
	{
		Connection conn;
		bool passed = true;

		// Test various port values
		uint16 ports[] = {0, 1, 10, 100, 255};
		for (int i = 0; i < 5; i++)
		{
			conn.SetSourcePort(ports[i]);
			if (conn.GetSourcePort() != ports[i])
				passed = false;

			conn.SetTargetPort(ports[i]);
			if (conn.GetTargetPort() != ports[i])
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Connection multiple clones
class TestConnectionMultipleClones : public TestCase
{
public:
	TestConnectionMultipleClones() : TestCase("Connection multiple clones") {}

	bool Run() override
	{
		Connection conn;
		conn.SetSourcePort(5);
		conn.SetTargetPort(10);

		bool passed = true;
		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = conn.Clone(nullptr);
			if (cloned == nullptr)
				passed = false;
			if (cloned->GetType() != Connection::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Connection source and target ports independent
class TestConnectionPortsIndependent : public TestCase
{
public:
	TestConnectionPortsIndependent() : TestCase("Connection ports independent") {}

	bool Run() override
	{
		Connection conn;

		conn.SetSourcePort(1);
		conn.SetTargetPort(2);

		bool passed = (conn.GetSourcePort() == 1);
		passed = passed && (conn.GetTargetPort() == 2);
		passed = passed && (conn.GetSourcePort() != conn.GetTargetPort());

		mPassed = passed;
		return passed;
	}
};

// Test Connection rapid port changes
class TestConnectionRapidPortChanges : public TestCase
{
public:
	TestConnectionRapidPortChanges() : TestCase("Connection rapid port changes") {}

	bool Run() override
	{
		Connection conn;
		bool passed = true;

		for (int i = 0; i < 100; i++)
		{
			conn.SetSourcePort(i % 256);
			conn.SetTargetPort((i + 50) % 256);

			if (conn.GetSourcePort() != (uint16)(i % 256))
				passed = false;
			if (conn.GetTargetPort() != (uint16)((i + 50) % 256))
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Connection on heap
class TestConnectionOnHeap : public TestCase
{
public:
	TestConnectionOnHeap() : TestCase("Connection on heap") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			Connection* conn = new Connection();
			conn->SetSourcePort(i);
			conn->SetTargetPort(i + 1);

			if (conn->GetSourcePort() != (uint16)i)
				passed = false;
			if (conn->GetTargetPort() != (uint16)(i + 1))
				passed = false;

			delete conn;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Connection TYPE_ID constant
class TestConnectionTypeIdConstant : public TestCase
{
public:
	TestConnectionTypeIdConstant() : TestCase("Connection TYPE_ID constant") {}

	bool Run() override
	{
		// TYPE_ID should be consistent
		bool passed = (Connection::TYPE_ID == Connection::TYPE_ID);

		Connection conn;
		passed = passed && (conn.GetType() == Connection::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test Connection initial ports invalid
class TestConnectionInitialPortsInvalid : public TestCase
{
public:
	TestConnectionInitialPortsInvalid() : TestCase("Connection initial ports invalid") {}

	bool Run() override
	{
		Connection conn;

		bool passed = (conn.GetSourcePort() == CORE_INVALIDINDEX16);
		passed = passed && (conn.GetTargetPort() == CORE_INVALIDINDEX16);

		mPassed = passed;
		return passed;
	}
};

// Test Connection nodes null initially
class TestConnectionNodesNullInitially : public TestCase
{
public:
	TestConnectionNodesNullInitially() : TestCase("Connection nodes null initially") {}

	bool Run() override
	{
		Connection conn;

		bool passed = (conn.GetSourceNode() == nullptr);
		passed = passed && (conn.GetTargetNode() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test Connection clone creates default state
class TestConnectionCloneDefaultState : public TestCase
{
public:
	TestConnectionCloneDefaultState() : TestCase("Connection clone creates default state") {}

	bool Run() override
	{
		Connection conn;
		conn.SetSourcePort(10);
		conn.SetTargetPort(20);

		GraphObject* cloned = conn.Clone(nullptr);

		// Clone creates a new default Connection (doesn't copy values)
		Connection* clonedConn = static_cast<Connection*>(cloned);
		bool passed = (clonedConn->GetSourcePort() == CORE_INVALIDINDEX16);
		passed = passed && (clonedConn->GetTargetPort() == CORE_INVALIDINDEX16);
		passed = passed && (clonedConn->GetSourceNode() == nullptr);
		passed = passed && (clonedConn->GetTargetNode() == nullptr);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ConnectionExtendedTest : public Test
{
public:
	ConnectionExtendedTest() : Test("Graph::Connection Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestConnectionConstruction());
		AddTest(*new TestConnectionGetType());
		AddTest(*new TestConnectionClone());
		AddTest(*new TestConnectionInitialState());
		AddTest(*new TestConnectionSetSourcePort());
		AddTest(*new TestConnectionSetTargetPort());
		AddTest(*new TestConnectionPortRange());
		AddTest(*new TestConnectionMultipleClones());
		AddTest(*new TestConnectionPortsIndependent());
		AddTest(*new TestConnectionRapidPortChanges());
		AddTest(*new TestConnectionOnHeap());
		AddTest(*new TestConnectionTypeIdConstant());
		AddTest(*new TestConnectionInitialPortsInvalid());
		AddTest(*new TestConnectionNodesNullInitially());
		AddTest(*new TestConnectionCloneDefaultState());
	}
};

Test* GetConnectionExtendedTest()
{
	static ConnectionExtendedTest test;
	return &test;
}
