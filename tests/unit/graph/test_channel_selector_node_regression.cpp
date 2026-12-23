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

// Regression tests for ChannelSelectorNode connection stability.
//
// Bug (v1.8.0): When the upstream node of a ChannelSelectorNode is failing
// (provides 0 channels), ChannelSelectorNode::Start() was called with an
// empty mapping and invoked InitOutputPorts(0), permanently deleting all
// downstream connections from the graph.
//
// Fix: ReInit() now keeps mIsInitialized=false when the connected input
// delivers 0 channels, preventing Start() from running. Start() also
// guards against resizing ports to 0 as defense-in-depth.

#include <Engine/Core/Test.h>
#include <Engine/Core/Time.h>
#include <Engine/Graph/Classifier.h>
#include <Engine/Graph/ChannelSelectorNode.h>
#include <Engine/Graph/Math1Node.h>

using namespace Core;


// Downstream connections must survive multiple ReInit cycles when the
// ChannelSelectorNode has no upstream (simulates a failing upstream node).
class TestChannelSelectorKeepsConnectionsOnZeroChannels : public TestCase
{
public:
	TestChannelSelectorKeepsConnectionsOnZeroChannels()
		: TestCase("ChannelSelectorNode keeps downstream connections when upstream provides 0 channels") {}

	bool Run() override
	{
		// Graph:  (no upstream)  -->  [ChannelSelectorNode]  -->  [Math1Node]
		//
		// Before the fix: ReInit() triggered Start() → InitOutputPorts(0) →
		// RemoveOutputPort() → mParentGraph->RemoveConnection() for every
		// downstream wire. The connection to Math1Node was permanently deleted.

		Classifier* classifier = new Classifier(nullptr);

		ChannelSelectorNode* selector = new ChannelSelectorNode(classifier);
		selector->Init();

		Math1Node* downstream = new Math1Node(classifier);
		downstream->Init();

		classifier->AddNode(selector);
		classifier->AddNode(downstream);

		// Wire selector output port 0 → downstream input port 0.
		// ChannelSelectorNode::Init() creates NUMPORTSDEFAULT (64) output ports.
		Connection* conn = classifier->AddConnection(
			selector,   0 /*output port 0*/,
			downstream, Math1Node::INPUTPORT /*= 0*/);

		bool passed = (conn != nullptr);

		const uint32 numConnBefore = classifier->GetNumConnections();
		passed = passed && (numConnBefore == 1);

		// Run several ReInit cycles. The selector has no upstream, so it
		// receives 0 channels. Before the fix this destroyed the connection.
		Time elapsed(0.0);
		const Time delta(1.0 / 60.0);

		for (int i = 0; i < 10; ++i)
		{
			classifier->ReInit(elapsed, delta);
			elapsed = elapsed + delta;
		}

		// Connection from selector to downstream must still exist.
		passed = passed && (classifier->GetNumConnections() == numConnBefore);

		delete classifier; // owns nodes and connections

		mPassed = passed;
		return passed;
	}
};


// ChannelSelectorNode must stay inactive (not start) when upstream provides 0 channels.
// This ensures Start() is never called and ports are never resized.
class TestChannelSelectorStaysInactiveOnZeroChannels : public TestCase
{
public:
	TestChannelSelectorStaysInactiveOnZeroChannels()
		: TestCase("ChannelSelectorNode stays inactive when upstream provides 0 channels") {}

	bool Run() override
	{
		Classifier* classifier = new Classifier(nullptr);

		ChannelSelectorNode* selector = new ChannelSelectorNode(classifier);
		selector->Init();
		classifier->AddNode(selector);

		Time elapsed(0.0);
		const Time delta(1.0 / 60.0);

		for (int i = 0; i < 5; ++i)
		{
			classifier->ReInit(elapsed, delta);
			elapsed = elapsed + delta;
		}

		// Node must remain inactive — it has no input channels.
		bool passed = !selector->IsInitialized();

		delete classifier;

		mPassed = passed;
		return passed;
	}
};


// Output port count must not collapse to 0 after ReInit cycles with no input.
class TestChannelSelectorOutputPortsPreservedOnZeroChannels : public TestCase
{
public:
	TestChannelSelectorOutputPortsPreservedOnZeroChannels()
		: TestCase("ChannelSelectorNode output ports preserved when upstream provides 0 channels") {}

	bool Run() override
	{
		Classifier* classifier = new Classifier(nullptr);

		ChannelSelectorNode* selector = new ChannelSelectorNode(classifier);
		selector->Init();
		classifier->AddNode(selector);

		const uint32 numPortsBefore = selector->GetNumOutputPorts();

		Time elapsed(0.0);
		const Time delta(1.0 / 60.0);

		for (int i = 0; i < 5; ++i)
		{
			classifier->ReInit(elapsed, delta);
			elapsed = elapsed + delta;
		}

		// Port count must not have been shrunk to 0.
		bool passed = (selector->GetNumOutputPorts() == numPortsBefore);

		delete classifier;

		mPassed = passed;
		return passed;
	}
};


class ChannelSelectorNodeRegressionTest : public Test
{
public:
	ChannelSelectorNodeRegressionTest()
		: Test("Graph::ChannelSelectorNode Regression Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelSelectorKeepsConnectionsOnZeroChannels());
		AddTest(*new TestChannelSelectorStaysInactiveOnZeroChannels());
		AddTest(*new TestChannelSelectorOutputPortsPreservedOnZeroChannels());
	}
};

Test* GetChannelSelectorNodeRegressionTest()
{
	static ChannelSelectorNodeRegressionTest test;
	return &test;
}
