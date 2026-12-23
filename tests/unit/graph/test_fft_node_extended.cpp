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
#include <Engine/Graph/FFTNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FFTNode multiple constructions
class TestFFTNodeMultipleConstruction : public TestCase
{
public:
	TestFFTNodeMultipleConstruction() : TestCase("FFTNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			FFTNode* node = new FFTNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != FFTNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode TYPE_ID consistency
class TestFFTNodeTypeIdConsistency : public TestCase
{
public:
	TestFFTNodeTypeIdConsistency() : TestCase("FFTNode TYPE_ID consistency") {}

	bool Run() override
	{
		FFTNode node1(nullptr);
		FFTNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == FFTNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode input port
class TestFFTNodeInputPort : public TestCase
{
public:
	TestFFTNodeInputPort() : TestCase("FFTNode input port") {}

	bool Run() override
	{
		bool passed = (FFTNode::INPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode output port
class TestFFTNodeOutputPort : public TestCase
{
public:
	TestFFTNodeOutputPort() : TestCase("FFTNode output port") {}

	bool Run() override
	{
		bool passed = (FFTNode::OUTPUTPORT_SPECTRUM == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode all attribute constants
class TestFFTNodeAllAttributeConstants : public TestCase
{
public:
	TestFFTNodeAllAttributeConstants() : TestCase("FFTNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (FFTNode::ATTRIB_FFTORDER == 0);
		passed = passed && (FFTNode::ATTRIB_WINDOWFUNCTION == 1);
		passed = passed && (FFTNode::ATTRIB_SHIFTSAMPLES == 2);
		passed = passed && (FFTNode::ATTRIB_ZEROPADDING == 3);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode clone type preservation
class TestFFTNodeCloneTypePreservation : public TestCase
{
public:
	TestFFTNodeCloneTypePreservation() : TestCase("FFTNode clone type preservation") {}

	bool Run() override
	{
		FFTNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != FFTNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode color components
class TestFFTNodeColorComponents : public TestCase
{
public:
	TestFFTNodeColorComponents() : TestCase("FFTNode color components") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode readable type content
class TestFFTNodeReadableTypeContent : public TestCase
{
public:
	TestFFTNodeReadableTypeContent() : TestCase("FFTNode readable type content") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "FFT") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode rule name format
class TestFFTNodeRuleNameFormat : public TestCase
{
public:
	TestFFTNodeRuleNameFormat() : TestCase("FFTNode rule name format") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode UUID validity
class TestFFTNodeUuidValidity : public TestCase
{
public:
	TestFFTNodeUuidValidity() : TestCase("FFTNode UUID validity") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode base type
class TestFFTNodeBaseType : public TestCase
{
public:
	TestFFTNodeBaseType() : TestCase("FFTNode base type") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode static UUID consistency
class TestFFTNodeStaticUuidConsistency : public TestCase
{
public:
	TestFFTNodeStaticUuidConsistency() : TestCase("FFTNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = FFTNode::Uuid();
		const char* uuid2 = FFTNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode rapid clones
class TestFFTNodeRapidClones : public TestCase
{
public:
	TestFFTNodeRapidClones() : TestCase("FFTNode rapid clones") {}

	bool Run() override
	{
		FFTNode node(nullptr);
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

// Test FFTNode palette category
class TestFFTNodePaletteCategory : public TestCase
{
public:
	TestFFTNodePaletteCategory() : TestCase("FFTNode palette category") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode color consistency
class TestFFTNodeColorConsistency : public TestCase
{
public:
	TestFFTNodeColorConsistency() : TestCase("FFTNode color consistency") {}

	bool Run() override
	{
		FFTNode node1(nullptr);
		FFTNode node2(nullptr);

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
class FFTNodeExtendedTest : public Test
{
public:
	FFTNodeExtendedTest() : Test("Graph::FFTNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFFTNodeMultipleConstruction());
		AddTest(*new TestFFTNodeTypeIdConsistency());
		AddTest(*new TestFFTNodeInputPort());
		AddTest(*new TestFFTNodeOutputPort());
		AddTest(*new TestFFTNodeAllAttributeConstants());
		AddTest(*new TestFFTNodeCloneTypePreservation());
		AddTest(*new TestFFTNodeColorComponents());
		AddTest(*new TestFFTNodeReadableTypeContent());
		AddTest(*new TestFFTNodeRuleNameFormat());
		AddTest(*new TestFFTNodeUuidValidity());
		AddTest(*new TestFFTNodeBaseType());
		AddTest(*new TestFFTNodeStaticUuidConsistency());
		AddTest(*new TestFFTNodeRapidClones());
		AddTest(*new TestFFTNodePaletteCategory());
		AddTest(*new TestFFTNodeColorConsistency());
	}
};

Test* GetFFTNodeExtendedTest()
{
	static FFTNodeExtendedTest test;
	return &test;
}
