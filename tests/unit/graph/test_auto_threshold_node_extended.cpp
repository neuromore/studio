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
#include <Engine/Graph/AutoThresholdNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test AutoThresholdNode multiple constructions
class TestAutoThresholdNodeMultipleConstruction : public TestCase
{
public:
	TestAutoThresholdNodeMultipleConstruction() : TestCase("AutoThresholdNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			AutoThresholdNode* node = new AutoThresholdNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != AutoThresholdNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode TYPE_ID consistency
class TestAutoThresholdNodeTypeIdConsistency : public TestCase
{
public:
	TestAutoThresholdNodeTypeIdConsistency() : TestCase("AutoThresholdNode TYPE_ID consistency") {}

	bool Run() override
	{
		AutoThresholdNode node1(nullptr);
		AutoThresholdNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == AutoThresholdNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode all input port constants
class TestAutoThresholdNodeAllInputPortConstants : public TestCase
{
public:
	TestAutoThresholdNodeAllInputPortConstants() : TestCase("AutoThresholdNode all input port constants") {}

	bool Run() override
	{
		bool passed = (AutoThresholdNode::INPUTPORT_SIGNAL == 0);
		passed = passed && (AutoThresholdNode::INPUTPORT_TARGET == 1);
		passed = passed && (AutoThresholdNode::INPUTPORT_HIGH == 2);
		passed = passed && (AutoThresholdNode::INPUTPORT_LOW == 3);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode all output port constants
class TestAutoThresholdNodeAllOutputPortConstants : public TestCase
{
public:
	TestAutoThresholdNodeAllOutputPortConstants() : TestCase("AutoThresholdNode all output port constants") {}

	bool Run() override
	{
		bool passed = (AutoThresholdNode::OUTPUTPORT_HIGH == 0);
		passed = passed && (AutoThresholdNode::OUTPUTPORT_LOW == 1);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode all attribute constants
class TestAutoThresholdNodeAllAttributeConstants : public TestCase
{
public:
	TestAutoThresholdNodeAllAttributeConstants() : TestCase("AutoThresholdNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (AutoThresholdNode::ATTRIB_NUMBINS == 0);
		passed = passed && (AutoThresholdNode::ATTRIB_NUMSAMPLES == 1);
		passed = passed && (AutoThresholdNode::ATTRIB_TARGETMODE == 2);
		passed = passed && (AutoThresholdNode::ATTRIB_INVERT_TARGET == 3);
		passed = passed && (AutoThresholdNode::ATTRIB_THRESHOLDINPUTMODE == 4);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode clone type preservation
class TestAutoThresholdNodeCloneTypePreservation : public TestCase
{
public:
	TestAutoThresholdNodeCloneTypePreservation() : TestCase("AutoThresholdNode clone type preservation") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != AutoThresholdNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode color components
class TestAutoThresholdNodeColorComponents : public TestCase
{
public:
	TestAutoThresholdNodeColorComponents() : TestCase("AutoThresholdNode color components") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode readable type content
class TestAutoThresholdNodeReadableTypeContent : public TestCase
{
public:
	TestAutoThresholdNodeReadableTypeContent() : TestCase("AutoThresholdNode readable type content") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Auto Threshold") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode rule name format
class TestAutoThresholdNodeRuleNameFormat : public TestCase
{
public:
	TestAutoThresholdNodeRuleNameFormat() : TestCase("AutoThresholdNode rule name format") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode UUID validity
class TestAutoThresholdNodeUuidValidity : public TestCase
{
public:
	TestAutoThresholdNodeUuidValidity() : TestCase("AutoThresholdNode UUID validity") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode base type
class TestAutoThresholdNodeBaseType : public TestCase
{
public:
	TestAutoThresholdNodeBaseType() : TestCase("AutoThresholdNode base type") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode static UUID consistency
class TestAutoThresholdNodeStaticUuidConsistency : public TestCase
{
public:
	TestAutoThresholdNodeStaticUuidConsistency() : TestCase("AutoThresholdNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = AutoThresholdNode::Uuid();
		const char* uuid2 = AutoThresholdNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode palette category
class TestAutoThresholdNodePaletteCategory : public TestCase
{
public:
	TestAutoThresholdNodePaletteCategory() : TestCase("AutoThresholdNode palette category") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode color consistency
class TestAutoThresholdNodeColorConsistency : public TestCase
{
public:
	TestAutoThresholdNodeColorConsistency() : TestCase("AutoThresholdNode color consistency") {}

	bool Run() override
	{
		AutoThresholdNode node1(nullptr);
		AutoThresholdNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode rapid clones
class TestAutoThresholdNodeRapidClones : public TestCase
{
public:
	TestAutoThresholdNodeRapidClones() : TestCase("AutoThresholdNode rapid clones") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);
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

// Main test class
class AutoThresholdNodeExtendedTest : public Test
{
public:
	AutoThresholdNodeExtendedTest() : Test("Graph::AutoThresholdNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestAutoThresholdNodeMultipleConstruction());
		AddTest(*new TestAutoThresholdNodeTypeIdConsistency());
		AddTest(*new TestAutoThresholdNodeAllInputPortConstants());
		AddTest(*new TestAutoThresholdNodeAllOutputPortConstants());
		AddTest(*new TestAutoThresholdNodeAllAttributeConstants());
		AddTest(*new TestAutoThresholdNodeCloneTypePreservation());
		AddTest(*new TestAutoThresholdNodeColorComponents());
		AddTest(*new TestAutoThresholdNodeReadableTypeContent());
		AddTest(*new TestAutoThresholdNodeRuleNameFormat());
		AddTest(*new TestAutoThresholdNodeUuidValidity());
		AddTest(*new TestAutoThresholdNodeBaseType());
		AddTest(*new TestAutoThresholdNodeStaticUuidConsistency());
		AddTest(*new TestAutoThresholdNodePaletteCategory());
		AddTest(*new TestAutoThresholdNodeColorConsistency());
		AddTest(*new TestAutoThresholdNodeRapidClones());
	}
};

Test* GetAutoThresholdNodeExtendedTest()
{
	static AutoThresholdNodeExtendedTest test;
	return &test;
}
