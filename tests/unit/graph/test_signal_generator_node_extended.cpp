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
#include <Engine/Graph/SignalGeneratorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SignalGeneratorNode multiple constructions
class TestSignalGeneratorNodeMultipleConstruction : public TestCase
{
public:
	TestSignalGeneratorNodeMultipleConstruction() : TestCase("SignalGeneratorNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			SignalGeneratorNode* node = new SignalGeneratorNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != SignalGeneratorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode TYPE_ID consistency
class TestSignalGeneratorNodeTypeIdConsistency : public TestCase
{
public:
	TestSignalGeneratorNodeTypeIdConsistency() : TestCase("SignalGeneratorNode TYPE_ID consistency") {}

	bool Run() override
	{
		SignalGeneratorNode node1(nullptr);
		SignalGeneratorNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == SignalGeneratorNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode output port
class TestSignalGeneratorNodeOutputPort : public TestCase
{
public:
	TestSignalGeneratorNodeOutputPort() : TestCase("SignalGeneratorNode output port") {}

	bool Run() override
	{
		bool passed = (SignalGeneratorNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode all signal type constants
class TestSignalGeneratorNodeAllSignalTypes : public TestCase
{
public:
	TestSignalGeneratorNodeAllSignalTypes() : TestCase("SignalGeneratorNode all signal types") {}

	bool Run() override
	{
		bool passed = (SignalGeneratorNode::SIGNALTYPE_SINE == 0);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_SQUARE == 1);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_NOISE == 2);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_RAMP == 3);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_SAWTOOTH == 4);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_TRIANGLE == 5);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_BRAINWAVE == 6);
		passed = passed && (SignalGeneratorNode::NUM_SIGNALTYPES == 7);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode clone type preservation
class TestSignalGeneratorNodeCloneTypePreservation : public TestCase
{
public:
	TestSignalGeneratorNodeCloneTypePreservation() : TestCase("SignalGeneratorNode clone type preservation") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != SignalGeneratorNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode color components
class TestSignalGeneratorNodeColorComponents : public TestCase
{
public:
	TestSignalGeneratorNodeColorComponents() : TestCase("SignalGeneratorNode color components") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode readable type content
class TestSignalGeneratorNodeReadableTypeContent : public TestCase
{
public:
	TestSignalGeneratorNodeReadableTypeContent() : TestCase("SignalGeneratorNode readable type content") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode rule name format
class TestSignalGeneratorNodeRuleNameFormat : public TestCase
{
public:
	TestSignalGeneratorNodeRuleNameFormat() : TestCase("SignalGeneratorNode rule name format") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode UUID validity
class TestSignalGeneratorNodeUuidValidity : public TestCase
{
public:
	TestSignalGeneratorNodeUuidValidity() : TestCase("SignalGeneratorNode UUID validity") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode base type
class TestSignalGeneratorNodeBaseType : public TestCase
{
public:
	TestSignalGeneratorNodeBaseType() : TestCase("SignalGeneratorNode base type") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode static UUID consistency
class TestSignalGeneratorNodeStaticUuidConsistency : public TestCase
{
public:
	TestSignalGeneratorNodeStaticUuidConsistency() : TestCase("SignalGeneratorNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = SignalGeneratorNode::Uuid();
		const char* uuid2 = SignalGeneratorNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode rapid clones
class TestSignalGeneratorNodeRapidClones : public TestCase
{
public:
	TestSignalGeneratorNodeRapidClones() : TestCase("SignalGeneratorNode rapid clones") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 20; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned == nullptr)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode palette category
class TestSignalGeneratorNodePaletteCategory : public TestCase
{
public:
	TestSignalGeneratorNodePaletteCategory() : TestCase("SignalGeneratorNode palette category") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode num sensors
class TestSignalGeneratorNodeNumSensors : public TestCase
{
public:
	TestSignalGeneratorNodeNumSensors() : TestCase("SignalGeneratorNode num sensors") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		bool passed = (node.GetNumSensors() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode color consistency
class TestSignalGeneratorNodeColorConsistency : public TestCase
{
public:
	TestSignalGeneratorNodeColorConsistency() : TestCase("SignalGeneratorNode color consistency") {}

	bool Run() override
	{
		SignalGeneratorNode node1(nullptr);
		SignalGeneratorNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SignalGeneratorNodeExtendedTest : public Test
{
public:
	SignalGeneratorNodeExtendedTest() : Test("Graph::SignalGeneratorNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSignalGeneratorNodeMultipleConstruction());
		AddTest(*new TestSignalGeneratorNodeTypeIdConsistency());
		AddTest(*new TestSignalGeneratorNodeOutputPort());
		AddTest(*new TestSignalGeneratorNodeAllSignalTypes());
		AddTest(*new TestSignalGeneratorNodeCloneTypePreservation());
		AddTest(*new TestSignalGeneratorNodeColorComponents());
		AddTest(*new TestSignalGeneratorNodeReadableTypeContent());
		AddTest(*new TestSignalGeneratorNodeRuleNameFormat());
		AddTest(*new TestSignalGeneratorNodeUuidValidity());
		AddTest(*new TestSignalGeneratorNodeBaseType());
		AddTest(*new TestSignalGeneratorNodeStaticUuidConsistency());
		AddTest(*new TestSignalGeneratorNodeRapidClones());
		AddTest(*new TestSignalGeneratorNodePaletteCategory());
		AddTest(*new TestSignalGeneratorNodeNumSensors());
		AddTest(*new TestSignalGeneratorNodeColorConsistency());
	}
};

Test* GetSignalGeneratorNodeExtendedTest()
{
	static SignalGeneratorNodeExtendedTest test;
	return &test;
}
