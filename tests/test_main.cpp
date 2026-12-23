/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
****************************************************************************/

#include <iostream>
#include <cmath>
#include <vector>

#include <Engine/Core/Math.h>
#include <Engine/Core/ComplexMath.h>
#include <Engine/Core/Array.h>
#include <Engine/Core/Test.h>
#include <Engine/Core/Timer.h>
#include <Engine/EngineManager.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/DSP/WindowFunction.h>
#include <Engine/DSP/Filter.h>
#include <Engine/DSP/Histogram.h>

using namespace Core;

// Test declarations
extern Test* GetMathBasicTest();
extern Test* GetMathExtendedTest();
extern Test* GetComplexMathTest();
extern Test* GetArrayTest();
extern Test* GetStringTest();
extern Test* GetColorTest();
extern Test* GetTimeTest();
extern Test* GetEventManagerTest();
extern Test* GetLogManagerTest();
extern Test* GetAttributesTest();
extern Test* GetCounterTest();
extern Test* GetTimerTest();
extern Test* GetJsonTest();
extern Test* GetThreadTest();
extern Test* GetMutexTest();
extern Test* GetVectorTest();
extern Test* GetVersionTest();
extern Test* GetAABBTest();
extern Test* GetFpsCounterTest();
extern Test* GetByteArrayTest();
extern Test* GetMemoryFileTest();
extern Test* GetStringCharacterTest();
extern Test* GetEventSourceTest();
extern Test* GetEventHandlerTest();
extern Test* GetStringIteratorTest();
extern Test* GetAttributeTypesTest();
extern Test* GetAttributeSettingsTest();
extern Test* GetAttributeSetTest();
extern Test* GetAttributeTextTest();
extern Test* GetAttributeStringArrayTest();
extern Test* GetAttributeFactoryTest();
extern Test* GetColorExtendedTest();
extern Test* GetMathHyperbolicTest();
extern Test* GetMathLogarithmsTest();
extern Test* GetMathAngleConversionTest();
extern Test* GetMathInterpolationTest();
extern Test* GetComplexMathExtendedTest();
extern Test* GetArrayExtendedTest();
extern Test* GetStringExtendedTest();
extern Test* GetTimeExtendedTest();
extern Test* GetVectorExtendedTest();
extern Test* GetTimerExtendedTest();
extern Test* GetCounterExtendedTest();
extern Test* GetAABBExtendedTest();
extern Test* GetByteArrayExtendedTest();
extern Test* GetFpsCounterExtendedTest();
extern Test* GetVersionExtendedTest();
extern Test* GetMemoryFileExtendedTest();
extern Test* GetJsonExtendedTest();
extern Test* GetStringIteratorExtendedTest();
extern Test* GetStringCharacterExtendedTest();
extern Test* GetAttributesExtendedTest();
extern Test* GetEventManagerExtendedTest();
extern Test* GetLogManagerExtendedTest();
extern Test* GetThreadExtendedTest();
extern Test* GetMutexExtendedTest();
extern Test* GetFilterTest();
extern Test* GetSpectrumTest();
extern Test* GetWindowFunctionTest();
extern Test* GetFFTTest();
extern Test* GetHistogramTest();
extern Test* GetFrequencyBandTest();
extern Test* GetChannelTest();
extern Test* GetMultiChannelTest();
extern Test* GetResampleProcessorTest();
extern Test* GetStatisticsProcessorTest();
extern Test* GetHrvProcessorTest();
extern Test* GetLinearFilterProcessorTest();
extern Test* GetFFTProcessorTest();
extern Test* GetClockGeneratorTest();
extern Test* GetChannelReaderTest();
extern Test* GetEpochTest();
extern Test* GetFilterGeneratorTest();
extern Test* GetHrvTimeDomainTest();
extern Test* GetMultiChannelReaderTest();
extern Test* GetSpectrumAnalyzerSettingsTest();
extern Test* GetChannelBaseTest();
extern Test* GetSpectrumExtendedTest();
extern Test* GetWindowFunctionExtendedTest();
extern Test* GetFrequencyBandExtendedTest();
extern Test* GetFilterExtendedTest();
extern Test* GetHistogramExtendedTest();
extern Test* GetEpochExtendedTest();
extern Test* GetChannelExtendedTest();
extern Test* GetFFTExtendedTest();
extern Test* GetMultiChannelExtendedTest();
extern Test* GetClockGeneratorExtendedTest();
extern Test* GetChannelReaderExtendedTest();
extern Test* GetResampleProcessorExtendedTest();
extern Test* GetStatisticsProcessorExtendedTest();
extern Test* GetStatisticsProcessorValuesTest();
extern Test* GetMultiChannelReaderExtendedTest();
extern Test* GetFFTProcessorExtendedTest();
extern Test* GetLinearFilterProcessorExtendedTest();
extern Test* GetHrvProcessorExtendedTest();
extern Test* GetPortTest();
extern Test* GetConnectionTest();
extern Test* GetMath1NodeTest();
extern Test* GetMath1NodeBehaviorTest();
extern Test* GetMath2NodeTest();
extern Test* GetMath2NodeBehaviorTest();
extern Test* GetCompareNodeTest();
extern Test* GetCompareNodeBehaviorTest();
extern Test* GetLogicNodeTest();
extern Test* GetLogicNodeBehaviorTest();
extern Test* GetThresholdNodeTest();
extern Test* GetSmoothNodeTest();
extern Test* GetDelayNodeTest();
extern Test* GetRemapNodeTest();
extern Test* GetFreezeNodeTest();
extern Test* GetSwitchNodeTest();
extern Test* GetOscillatorNodeTest();
extern Test* GetSignalGeneratorNodeTest();
extern Test* GetChannelMathNodeTest();
extern Test* GetStatisticsNodeTest();
extern Test* GetStatisticsNodeBehaviorTest();
extern Test* GetThresholdNodeBehaviorTest();
extern Test* GetSmoothNodeBehaviorTest();
extern Test* GetRemapNodeBehaviorTest();
extern Test* GetChannelMathNodeBehaviorTest();
extern Test* GetOscillatorNodeBehaviorTest();
extern Test* GetIntegralNodeBehaviorTest();
extern Test* GetPairwiseMathNodeBehaviorTest();
extern Test* GetDelayNodeBehaviorTest();
extern Test* GetFreezeNodeBehaviorTest();
extern Test* GetSwitchNodeBehaviorTest();
extern Test* GetSignalGeneratorNodeBehaviorTest();
extern Test* GetWaveformNodeBehaviorTest();
extern Test* GetSampleGateNodeBehaviorTest();
extern Test* GetChannelSelectorNodeBehaviorTest();
extern Test* GetChannelMergerNodeBehaviorTest();
extern Test* GetResampleNodeBehaviorTest();
extern Test* GetAutoThresholdNodeBehaviorTest();
extern Test* GetFFTNodeBehaviorTest();
extern Test* GetLinearFilterNodeBehaviorTest();
extern Test* GetBiquadFilterNodeBehaviorTest();
extern Test* GetDominantFrequencyNodeBehaviorTest();
extern Test* GetFrequencyBandNodeBehaviorTest();
extern Test* GetBinSelectorNodeBehaviorTest();
extern Test* GetChannelTransposerNodeBehaviorTest();
extern Test* GetHrvNodeBehaviorTest();
extern Test* GetFFTNodeTest();
extern Test* GetIntegralNodeTest();
extern Test* GetFrequencyBandNodeTest();
extern Test* GetLinearFilterNodeTest();
extern Test* GetResampleNodeTest();
extern Test* GetHrvNodeTest();
extern Test* GetChannelSelectorNodeTest();
extern Test* GetChannelMergerNodeTest();
extern Test* GetChannelTransposerNodeTest();
extern Test* GetParameterNodeTest();
extern Test* GetWaveformNodeTest();
extern Test* GetChannelInfoNodeTest();
extern Test* GetSessionInfoNodeTest();
extern Test* GetSessionTimeNodeTest();
extern Test* GetPointsNodeTest();
extern Test* GetAnnotationNodeTest();
extern Test* GetMetaInfoNodeTest();
extern Test* GetViewNodeTest();
extern Test* GetCustomFeedbackNodeTest();
extern Test* GetBodyFeedbackNodeTest();
extern Test* GetAutoThresholdNodeTest();
extern Test* GetBinSelectorNodeTest();
extern Test* GetBiquadFilterNodeTest();
extern Test* GetDominantFrequencyNodeTest();
extern Test* GetToneGeneratorNodeTest();
extern Test* GetRenameNodeTest();
extern Test* GetSampleGateNodeTest();
extern Test* GetPairwiseMathNodeTest();
extern Test* GetRecolorNodeTest();
extern Test* GetMultiParameterNodeTest();
extern Test* GetCloudInputNodeTest();
extern Test* GetCloudOutputNodeTest();
extern Test* GetOscInputNodeTest();
extern Test* GetOscOutputNodeTest();
extern Test* GetFileReaderNodeTest();
extern Test* GetFileWriterNodeTest();
extern Test* GetAVEColorNodeTest();
extern Test* GetColorWheelNodeTest();
extern Test* GetLoretaNodeTest();
extern Test* GetVolumeControlNodeTest();
extern Test* GetScreenBrightnessNodeTest();
extern Test* GetSpeedControlNodeTest();
extern Test* GetSunControlNodeTest();
extern Test* GetFogControlNodeTest();
extern Test* GetCloudsControlNodeTest();
extern Test* GetRainControlNodeTest();
extern Test* GetVignetteControlNodeTest();
extern Test* GetPortExtendedTest();
extern Test* GetConnectionExtendedTest();
extern Test* GetMath1NodeExtendedTest();
extern Test* GetMath2NodeExtendedTest();
extern Test* GetCompareNodeExtendedTest();
extern Test* GetLogicNodeExtendedTest();
extern Test* GetThresholdNodeExtendedTest();
extern Test* GetSmoothNodeExtendedTest();
extern Test* GetDelayNodeExtendedTest();
extern Test* GetRemapNodeExtendedTest();
extern Test* GetFreezeNodeExtendedTest();
extern Test* GetSwitchNodeExtendedTest();
extern Test* GetOscillatorNodeExtendedTest();
extern Test* GetSignalGeneratorNodeExtendedTest();
extern Test* GetStatisticsNodeExtendedTest();
extern Test* GetChannelMathNodeExtendedTest();
extern Test* GetFFTNodeExtendedTest();
extern Test* GetIntegralNodeExtendedTest();
extern Test* GetFrequencyBandNodeExtendedTest();
extern Test* GetLinearFilterNodeExtendedTest();
extern Test* GetResampleNodeExtendedTest();
extern Test* GetHrvNodeExtendedTest();
extern Test* GetChannelSelectorNodeExtendedTest();
extern Test* GetChannelSelectorNodeRegressionTest();
extern Test* GetChannelMergerNodeExtendedTest();
extern Test* GetChannelTransposerNodeExtendedTest();
extern Test* GetParameterNodeExtendedTest();
extern Test* GetWaveformNodeExtendedTest();
extern Test* GetChannelInfoNodeExtendedTest();
extern Test* GetSessionInfoNodeExtendedTest();
extern Test* GetSessionTimeNodeExtendedTest();
extern Test* GetPointsNodeExtendedTest();
extern Test* GetAnnotationNodeExtendedTest();
extern Test* GetMetaInfoNodeExtendedTest();
extern Test* GetViewNodeExtendedTest();
extern Test* GetCustomFeedbackNodeExtendedTest();
extern Test* GetBodyFeedbackNodeExtendedTest();
extern Test* GetAutoThresholdNodeExtendedTest();
extern Test* GetBinSelectorNodeExtendedTest();
extern Test* GetBiquadFilterNodeExtendedTest();
extern Test* GetDominantFrequencyNodeExtendedTest();
extern Test* GetToneGeneratorNodeExtendedTest();
extern Test* GetRenameNodeExtendedTest();
extern Test* GetSampleGateNodeExtendedTest();
extern Test* GetPairwiseMathNodeExtendedTest();
extern Test* GetRecolorNodeExtendedTest();
extern Test* GetMultiParameterNodeExtendedTest();
extern Test* GetCloudInputNodeExtendedTest();
extern Test* GetCloudOutputNodeExtendedTest();
extern Test* GetOscInputNodeExtendedTest();
extern Test* GetOscOutputNodeExtendedTest();
extern Test* GetFileReaderNodeExtendedTest();
extern Test* GetFileWriterNodeExtendedTest();
extern Test* GetAVEColorNodeExtendedTest();
extern Test* GetColorWheelNodeExtendedTest();
extern Test* GetLoretaNodeExtendedTest();
extern Test* GetVolumeControlNodeExtendedTest();
extern Test* GetScreenBrightnessNodeExtendedTest();
extern Test* GetSpeedControlNodeExtendedTest();
extern Test* GetSunControlNodeExtendedTest();
extern Test* GetFogControlNodeExtendedTest();
extern Test* GetCloudsControlNodeExtendedTest();
extern Test* GetRainControlNodeExtendedTest();
extern Test* GetEntryStateTest();
extern Test* GetExitStateTest();
extern Test* GetActionStateTest();
extern Test* GetTimerStateTest();
extern Test* GetSyncStateTest();
extern Test* GetSwitchStateTest();
extern Test* GetStateTransitionTest();
extern Test* GetTimeConditionTest();
extern Test* GetFeedbackConditionTest();
extern Test* GetButtonConditionTest();
extern Test* GetAudioConditionTest();
extern Test* GetVideoConditionTest();
extern Test* GetClassifierTest();
extern Test* GetStateMachineTest();
extern Test* GetActionsTest();
extern Test* GetActionSetTest();
extern Test* GetFFTValuesTest();
extern Test* GetFilterValuesTest();
extern Test* GetChannelOperationsTest();
extern Test* GetMathEdgeCasesTest();
extern Test* GetArrayOperationsTest();
extern Test* GetStringOperationsTest();
extern Test* GetHRVExtendedValuesTest();
extern Test* GetSpectrumValuesTest();
extern Test* GetMultiChannelValuesTest();
extern Test* GetColorOperationsTest();
extern Test* GetJSONOperationsTest();
extern Test* GetChannelBufferTest();
extern Test* GetTimeOperationsTest();
extern Test* GetVectorOperationsTest();
extern Test* GetWindowValuesTest();
extern Test* GetHistogramValuesTest();
extern Test* GetFilterDesignTest();
extern Test* GetFFTProcessingTest();
extern Test* GetArraySortingTest();
extern Test* GetStringFormattingTest();
extern Test* GetMathTrigonometryTest();
extern Test* GetChannelSyncTest();
extern Test* GetSpectrumAnalysisTest();
extern Test* GetComplexOperationsTest();
extern Test* GetMathPowerTest();
extern Test* GetMathClampingTest();
extern Test* GetMathRandomTest();
extern Test* GetMathValidationTest();
extern Test* GetMathFModTest();
extern Test* GetChannelTimingTest();
extern Test* GetMultiChannelOpsTest();
extern Test* GetMathLog2Test();
extern Test* GetMathPowerOfTwoTest();
extern Test* GetSwapTest();
extern Test* GetChannelReaderOpsTest();
extern Test* GetClockGeneratorOpsTest();
extern Test* GetMathAbsCeilFloorTest();
extern Test* GetMathExpLogTest();
extern Test* GetMathATan2Test();
extern Test* GetEpochOperationsTest();
extern Test* GetFilterGeneratorOpsTest();
extern Test* GetMathSignTest();
extern Test* GetHistogramOperationsTest();
extern Test* GetSpectrumStatisticsTest();
extern Test* GetWindowOperationsTest();
extern Test* GetFrequencyBandOperationsTest();
extern Test* GetMathMiscTest();
extern Test* GetArrayCapacityTest();
extern Test* GetStringSearchTest();
extern Test* GetColorComponentsTest();
extern Test* GetFFTBasicTest();
extern Test* GetChannelStreamTest();
extern Test* GetSpectrumBinsTest();
extern Test* GetMultiChannelChannelsTest();
extern Test* GetMathRoundingTest();
extern Test* GetArrayIterationTest();
extern Test* GetStringManipulationTest();
extern Test* GetTimeArithmeticTest();

// Integration tests
extern Test* GetEEGPipelineIntegrationTest();
extern Test* GetFilterChainIntegrationTest();
extern Test* GetMultiChannelProcessingIntegrationTest();
extern Test* GetResamplingPipelineIntegrationTest();
extern Test* GetStateMachineSignalIntegrationTest();
extern Test* GetFeedbackLoopIntegrationTest();
extern Test* GetDeviceSimulationIntegrationTest();
extern Test* GetSpectralAnalysisIntegrationTest();

struct TestInfo { const char* name; Test* (*create)(); };

static TestInfo tests[] = {
	{"MathBasic", GetMathBasicTest},
	{"MathExtended", GetMathExtendedTest},
	{"MathHyperbolic", GetMathHyperbolicTest},
	{"MathLogarithms", GetMathLogarithmsTest},
	{"MathAngleConversion", GetMathAngleConversionTest},
	{"MathInterpolation", GetMathInterpolationTest},
	{"ComplexMath", GetComplexMathTest},
	{"ComplexMathExtended", GetComplexMathExtendedTest},
	{"Array", GetArrayTest},
	{"ArrayExtended", GetArrayExtendedTest},
	{"String", GetStringTest},
	{"StringExtended", GetStringExtendedTest},
	{"StringCharacter", GetStringCharacterTest},
	{"StringCharacterExtended", GetStringCharacterExtendedTest},
	{"StringIterator", GetStringIteratorTest},
	{"StringIteratorExtended", GetStringIteratorExtendedTest},
	{"Color", GetColorTest},
	{"ColorExtended", GetColorExtendedTest},
	{"Time", GetTimeTest},
	{"TimeExtended", GetTimeExtendedTest},
	{"Timer", GetTimerTest},
	{"TimerExtended", GetTimerExtendedTest},
	{"Counter", GetCounterTest},
	{"CounterExtended", GetCounterExtendedTest},
	{"Vector", GetVectorTest},
	{"VectorExtended", GetVectorExtendedTest},
	{"Version", GetVersionTest},
	{"VersionExtended", GetVersionExtendedTest},
	{"AABB", GetAABBTest},
	{"AABBExtended", GetAABBExtendedTest},
	{"FpsCounter", GetFpsCounterTest},
	{"FpsCounterExtended", GetFpsCounterExtendedTest},
	{"ByteArray", GetByteArrayTest},
	{"ByteArrayExtended", GetByteArrayExtendedTest},
	{"MemoryFile", GetMemoryFileTest},
	{"MemoryFileExtended", GetMemoryFileExtendedTest},
	{"Json", GetJsonTest},
	{"JsonExtended", GetJsonExtendedTest},
	{"Attributes", GetAttributesTest},
	{"AttributesExtended", GetAttributesExtendedTest},
	{"AttributeTypes", GetAttributeTypesTest},
	{"AttributeSettings", GetAttributeSettingsTest},
	{"AttributeSet", GetAttributeSetTest},
	{"AttributeText", GetAttributeTextTest},
	{"AttributeStringArray", GetAttributeStringArrayTest},
	{"AttributeFactory", GetAttributeFactoryTest},
	{"EventManager", GetEventManagerTest},
	{"EventManagerExtended", GetEventManagerExtendedTest},
	{"EventSource", GetEventSourceTest},
	{"EventHandler", GetEventHandlerTest},
	{"LogManager", GetLogManagerTest},
	{"LogManagerExtended", GetLogManagerExtendedTest},
	{"Thread", GetThreadTest},
	{"ThreadExtended", GetThreadExtendedTest},
	{"Mutex", GetMutexTest},
	{"MutexExtended", GetMutexExtendedTest},
	{"Filter", GetFilterTest},
	{"FilterExtended", GetFilterExtendedTest},
	{"Spectrum", GetSpectrumTest},
	{"SpectrumExtended", GetSpectrumExtendedTest},
	{"WindowFunction", GetWindowFunctionTest},
	{"WindowFunctionExtended", GetWindowFunctionExtendedTest},
	{"FFT", GetFFTTest},
	{"FFTExtended", GetFFTExtendedTest},
	{"Histogram", GetHistogramTest},
	{"HistogramExtended", GetHistogramExtendedTest},
	{"FrequencyBand", GetFrequencyBandTest},
	{"FrequencyBandExtended", GetFrequencyBandExtendedTest},
	{"Channel", GetChannelTest},
	{"ChannelExtended", GetChannelExtendedTest},
	{"ChannelBase", GetChannelBaseTest},
	{"MultiChannel", GetMultiChannelTest},
	{"MultiChannelExtended", GetMultiChannelExtendedTest},
	{"Epoch", GetEpochTest},
	{"EpochExtended", GetEpochExtendedTest},
	{"ClockGenerator", GetClockGeneratorTest},
	{"ClockGeneratorExtended", GetClockGeneratorExtendedTest},
	{"ChannelReader", GetChannelReaderTest},
	{"ChannelReaderExtended", GetChannelReaderExtendedTest},
	{"MultiChannelReader", GetMultiChannelReaderTest},
	{"MultiChannelReaderExtended", GetMultiChannelReaderExtendedTest},
	{"ResampleProcessor", GetResampleProcessorTest},
	{"ResampleProcessorExtended", GetResampleProcessorExtendedTest},
	{"StatisticsProcessor", GetStatisticsProcessorTest},
	{"StatisticsProcessorExtended", GetStatisticsProcessorExtendedTest},
	{"StatisticsProcessorValues", GetStatisticsProcessorValuesTest},
	{"FFTProcessor", GetFFTProcessorTest},
	{"FFTProcessorExtended", GetFFTProcessorExtendedTest},
	{"LinearFilterProcessor", GetLinearFilterProcessorTest},
	{"LinearFilterProcessorExtended", GetLinearFilterProcessorExtendedTest},
	{"HrvProcessor", GetHrvProcessorTest},
	{"HrvProcessorExtended", GetHrvProcessorExtendedTest},
	{"FilterGenerator", GetFilterGeneratorTest},
	{"HrvTimeDomain", GetHrvTimeDomainTest},
	{"SpectrumAnalyzerSettings", GetSpectrumAnalyzerSettingsTest},
	{"Port", GetPortTest},
	{"PortExtended", GetPortExtendedTest},
	{"Connection", GetConnectionTest},
	{"ConnectionExtended", GetConnectionExtendedTest},
	{"Math1Node", GetMath1NodeTest},
	{"Math1NodeExtended", GetMath1NodeExtendedTest},
	{"Math1NodeBehavior", GetMath1NodeBehaviorTest},
	{"Math2Node", GetMath2NodeTest},
	{"Math2NodeExtended", GetMath2NodeExtendedTest},
	{"Math2NodeBehavior", GetMath2NodeBehaviorTest},
	{"CompareNode", GetCompareNodeTest},
	{"CompareNodeExtended", GetCompareNodeExtendedTest},
	{"CompareNodeBehavior", GetCompareNodeBehaviorTest},
	{"LogicNode", GetLogicNodeTest},
	{"LogicNodeExtended", GetLogicNodeExtendedTest},
	{"LogicNodeBehavior", GetLogicNodeBehaviorTest},
	{"ThresholdNode", GetThresholdNodeTest},
	{"ThresholdNodeExtended", GetThresholdNodeExtendedTest},
	{"SmoothNode", GetSmoothNodeTest},
	{"SmoothNodeExtended", GetSmoothNodeExtendedTest},
	{"DelayNode", GetDelayNodeTest},
	{"DelayNodeExtended", GetDelayNodeExtendedTest},
	{"RemapNode", GetRemapNodeTest},
	{"RemapNodeExtended", GetRemapNodeExtendedTest},
	{"FreezeNode", GetFreezeNodeTest},
	{"FreezeNodeExtended", GetFreezeNodeExtendedTest},
	{"SwitchNode", GetSwitchNodeTest},
	{"SwitchNodeExtended", GetSwitchNodeExtendedTest},
	{"OscillatorNode", GetOscillatorNodeTest},
	{"OscillatorNodeExtended", GetOscillatorNodeExtendedTest},
	{"SignalGeneratorNode", GetSignalGeneratorNodeTest},
	{"SignalGeneratorNodeExtended", GetSignalGeneratorNodeExtendedTest},
	{"ChannelMathNode", GetChannelMathNodeTest},
	{"ChannelMathNodeExtended", GetChannelMathNodeExtendedTest},
	{"StatisticsNode", GetStatisticsNodeTest},
	{"StatisticsNodeExtended", GetStatisticsNodeExtendedTest},
	{"StatisticsNodeBehavior", GetStatisticsNodeBehaviorTest},
	{"ThresholdNodeBehavior", GetThresholdNodeBehaviorTest},
	{"SmoothNodeBehavior", GetSmoothNodeBehaviorTest},
	{"RemapNodeBehavior", GetRemapNodeBehaviorTest},
	{"ChannelMathNodeBehavior", GetChannelMathNodeBehaviorTest},
	{"OscillatorNodeBehavior", GetOscillatorNodeBehaviorTest},
	{"IntegralNodeBehavior", GetIntegralNodeBehaviorTest},
	{"PairwiseMathNodeBehavior", GetPairwiseMathNodeBehaviorTest},
	{"DelayNodeBehavior", GetDelayNodeBehaviorTest},
	{"FreezeNodeBehavior", GetFreezeNodeBehaviorTest},
	{"SwitchNodeBehavior", GetSwitchNodeBehaviorTest},
	{"SignalGeneratorNodeBehavior", GetSignalGeneratorNodeBehaviorTest},
	{"WaveformNodeBehavior", GetWaveformNodeBehaviorTest},
	{"SampleGateNodeBehavior", GetSampleGateNodeBehaviorTest},
	{"ChannelSelectorNodeBehavior", GetChannelSelectorNodeBehaviorTest},
	{"ChannelMergerNodeBehavior", GetChannelMergerNodeBehaviorTest},
	{"ResampleNodeBehavior", GetResampleNodeBehaviorTest},
	{"AutoThresholdNodeBehavior", GetAutoThresholdNodeBehaviorTest},
	{"FFTNodeBehavior", GetFFTNodeBehaviorTest},
	{"LinearFilterNodeBehavior", GetLinearFilterNodeBehaviorTest},
	{"BiquadFilterNodeBehavior", GetBiquadFilterNodeBehaviorTest},
	{"DominantFrequencyNodeBehavior", GetDominantFrequencyNodeBehaviorTest},
	{"FrequencyBandNodeBehavior", GetFrequencyBandNodeBehaviorTest},
	{"BinSelectorNodeBehavior", GetBinSelectorNodeBehaviorTest},
	{"ChannelTransposerNodeBehavior", GetChannelTransposerNodeBehaviorTest},
	{"HrvNodeBehavior", GetHrvNodeBehaviorTest},
	{"FFTNode", GetFFTNodeTest},
	{"FFTNodeExtended", GetFFTNodeExtendedTest},
	{"IntegralNode", GetIntegralNodeTest},
	{"IntegralNodeExtended", GetIntegralNodeExtendedTest},
	{"FrequencyBandNode", GetFrequencyBandNodeTest},
	{"FrequencyBandNodeExtended", GetFrequencyBandNodeExtendedTest},
	{"LinearFilterNode", GetLinearFilterNodeTest},
	{"LinearFilterNodeExtended", GetLinearFilterNodeExtendedTest},
	{"ResampleNode", GetResampleNodeTest},
	{"ResampleNodeExtended", GetResampleNodeExtendedTest},
	{"HrvNode", GetHrvNodeTest},
	{"HrvNodeExtended", GetHrvNodeExtendedTest},
	{"ChannelSelectorNode", GetChannelSelectorNodeTest},
	{"ChannelSelectorNodeExtended", GetChannelSelectorNodeExtendedTest},
	{"ChannelSelectorNodeRegression", GetChannelSelectorNodeRegressionTest},
	{"ChannelMergerNode", GetChannelMergerNodeTest},
	{"ChannelMergerNodeExtended", GetChannelMergerNodeExtendedTest},
	{"ChannelTransposerNode", GetChannelTransposerNodeTest},
	{"ChannelTransposerNodeExtended", GetChannelTransposerNodeExtendedTest},
	{"ParameterNode", GetParameterNodeTest},
	{"ParameterNodeExtended", GetParameterNodeExtendedTest},
	{"WaveformNode", GetWaveformNodeTest},
	{"WaveformNodeExtended", GetWaveformNodeExtendedTest},
	{"ChannelInfoNode", GetChannelInfoNodeTest},
	{"ChannelInfoNodeExtended", GetChannelInfoNodeExtendedTest},
	{"SessionInfoNode", GetSessionInfoNodeTest},
	{"SessionInfoNodeExtended", GetSessionInfoNodeExtendedTest},
	{"SessionTimeNode", GetSessionTimeNodeTest},
	{"SessionTimeNodeExtended", GetSessionTimeNodeExtendedTest},
	{"PointsNode", GetPointsNodeTest},
	{"PointsNodeExtended", GetPointsNodeExtendedTest},
	{"AnnotationNode", GetAnnotationNodeTest},
	{"AnnotationNodeExtended", GetAnnotationNodeExtendedTest},
	{"MetaInfoNode", GetMetaInfoNodeTest},
	{"MetaInfoNodeExtended", GetMetaInfoNodeExtendedTest},
	{"ViewNode", GetViewNodeTest},
	{"ViewNodeExtended", GetViewNodeExtendedTest},
	{"CustomFeedbackNode", GetCustomFeedbackNodeTest},
	{"CustomFeedbackNodeExtended", GetCustomFeedbackNodeExtendedTest},
	{"BodyFeedbackNode", GetBodyFeedbackNodeTest},
	{"BodyFeedbackNodeExtended", GetBodyFeedbackNodeExtendedTest},
	{"AutoThresholdNode", GetAutoThresholdNodeTest},
	{"AutoThresholdNodeExtended", GetAutoThresholdNodeExtendedTest},
	{"BinSelectorNode", GetBinSelectorNodeTest},
	{"BinSelectorNodeExtended", GetBinSelectorNodeExtendedTest},
	{"BiquadFilterNode", GetBiquadFilterNodeTest},
	{"BiquadFilterNodeExtended", GetBiquadFilterNodeExtendedTest},
	{"DominantFrequencyNode", GetDominantFrequencyNodeTest},
	{"DominantFrequencyNodeExtended", GetDominantFrequencyNodeExtendedTest},
	{"ToneGeneratorNode", GetToneGeneratorNodeTest},
	{"ToneGeneratorNodeExtended", GetToneGeneratorNodeExtendedTest},
	{"RenameNode", GetRenameNodeTest},
	{"RenameNodeExtended", GetRenameNodeExtendedTest},
	{"SampleGateNode", GetSampleGateNodeTest},
	{"SampleGateNodeExtended", GetSampleGateNodeExtendedTest},
	{"PairwiseMathNode", GetPairwiseMathNodeTest},
	{"PairwiseMathNodeExtended", GetPairwiseMathNodeExtendedTest},
	{"RecolorNode", GetRecolorNodeTest},
	{"RecolorNodeExtended", GetRecolorNodeExtendedTest},
	{"MultiParameterNode", GetMultiParameterNodeTest},
	{"MultiParameterNodeExtended", GetMultiParameterNodeExtendedTest},
	{"CloudInputNode", GetCloudInputNodeTest},
	{"CloudInputNodeExtended", GetCloudInputNodeExtendedTest},
	{"CloudOutputNode", GetCloudOutputNodeTest},
	{"CloudOutputNodeExtended", GetCloudOutputNodeExtendedTest},
	{"OscInputNode", GetOscInputNodeTest},
	{"OscInputNodeExtended", GetOscInputNodeExtendedTest},
	{"OscOutputNode", GetOscOutputNodeTest},
	{"OscOutputNodeExtended", GetOscOutputNodeExtendedTest},
	{"FileReaderNode", GetFileReaderNodeTest},
	{"FileReaderNodeExtended", GetFileReaderNodeExtendedTest},
	{"FileWriterNode", GetFileWriterNodeTest},
	{"FileWriterNodeExtended", GetFileWriterNodeExtendedTest},
	{"AVEColorNode", GetAVEColorNodeTest},
	{"AVEColorNodeExtended", GetAVEColorNodeExtendedTest},
	{"ColorWheelNode", GetColorWheelNodeTest},
	{"ColorWheelNodeExtended", GetColorWheelNodeExtendedTest},
	{"LoretaNode", GetLoretaNodeTest},
	{"LoretaNodeExtended", GetLoretaNodeExtendedTest},
	{"VolumeControlNode", GetVolumeControlNodeTest},
	{"VolumeControlNodeExtended", GetVolumeControlNodeExtendedTest},
	{"ScreenBrightnessNode", GetScreenBrightnessNodeTest},
	{"ScreenBrightnessNodeExtended", GetScreenBrightnessNodeExtendedTest},
	{"SpeedControlNode", GetSpeedControlNodeTest},
	{"SpeedControlNodeExtended", GetSpeedControlNodeExtendedTest},
	{"SunControlNode", GetSunControlNodeTest},
	{"SunControlNodeExtended", GetSunControlNodeExtendedTest},
	{"FogControlNode", GetFogControlNodeTest},
	{"FogControlNodeExtended", GetFogControlNodeExtendedTest},
	{"CloudsControlNode", GetCloudsControlNodeTest},
	{"CloudsControlNodeExtended", GetCloudsControlNodeExtendedTest},
	{"RainControlNode", GetRainControlNodeTest},
	{"RainControlNodeExtended", GetRainControlNodeExtendedTest},
	{"VignetteControlNode", GetVignetteControlNodeTest},
	{"EntryState", GetEntryStateTest},
	{"ExitState", GetExitStateTest},
	{"ActionState", GetActionStateTest},
	{"TimerState", GetTimerStateTest},
	{"SyncState", GetSyncStateTest},
	{"SwitchState", GetSwitchStateTest},
	{"StateTransition", GetStateTransitionTest},
	{"TimeCondition", GetTimeConditionTest},
	{"FeedbackCondition", GetFeedbackConditionTest},
	{"ButtonCondition", GetButtonConditionTest},
	{"AudioCondition", GetAudioConditionTest},
	{"VideoCondition", GetVideoConditionTest},
	{"Classifier", GetClassifierTest},
	{"StateMachine", GetStateMachineTest},
	{"Actions", GetActionsTest},
	{"ActionSet", GetActionSetTest},
	{"FFTValues", GetFFTValuesTest},
	{"FilterValues", GetFilterValuesTest},
	{"ChannelOperations", GetChannelOperationsTest},
	{"MathEdgeCases", GetMathEdgeCasesTest},
	{"ArrayOperations", GetArrayOperationsTest},
	{"StringOperations", GetStringOperationsTest},
	{"HRVExtendedValues", GetHRVExtendedValuesTest},
	{"SpectrumValues", GetSpectrumValuesTest},
	{"MultiChannelValues", GetMultiChannelValuesTest},
	{"ColorOperations", GetColorOperationsTest},
	{"JSONOperations", GetJSONOperationsTest},
	{"ChannelBuffer", GetChannelBufferTest},
	{"TimeOperations", GetTimeOperationsTest},
	{"VectorOperations", GetVectorOperationsTest},
	{"WindowValues", GetWindowValuesTest},
	{"HistogramValues", GetHistogramValuesTest},
	{"FilterDesign", GetFilterDesignTest},
	{"FFTProcessing", GetFFTProcessingTest},
	{"ArraySorting", GetArraySortingTest},
	{"StringFormatting", GetStringFormattingTest},
	{"MathTrigonometry", GetMathTrigonometryTest},
	{"ChannelSync", GetChannelSyncTest},
	{"SpectrumAnalysis", GetSpectrumAnalysisTest},
	{"ComplexOperations", GetComplexOperationsTest},
	{"MathPower", GetMathPowerTest},
	{"MathClamping", GetMathClampingTest},
	{"MathRandom", GetMathRandomTest},
	{"MathValidation", GetMathValidationTest},
	{"MathFMod", GetMathFModTest},
	{"ChannelTiming", GetChannelTimingTest},
	{"MultiChannelOps", GetMultiChannelOpsTest},
	{"MathLog2", GetMathLog2Test},
	{"MathPowerOfTwo", GetMathPowerOfTwoTest},
	{"Swap", GetSwapTest},
	{"ChannelReaderOps", GetChannelReaderOpsTest},
	{"ClockGeneratorOps", GetClockGeneratorOpsTest},
	{"MathAbsCeilFloor", GetMathAbsCeilFloorTest},
	{"MathExpLog", GetMathExpLogTest},
	{"MathATan2", GetMathATan2Test},
	{"EpochOperations", GetEpochOperationsTest},
	{"FilterGeneratorOps", GetFilterGeneratorOpsTest},
	{"MathSign", GetMathSignTest},
	{"HistogramOperations", GetHistogramOperationsTest},
	{"SpectrumStatistics", GetSpectrumStatisticsTest},
	{"WindowOperations", GetWindowOperationsTest},
	{"FrequencyBandOperations", GetFrequencyBandOperationsTest},
	{"MathMisc", GetMathMiscTest},
	{"ArrayCapacity", GetArrayCapacityTest},
	{"StringSearch", GetStringSearchTest},
	{"ColorComponents", GetColorComponentsTest},
	{"FFTBasic", GetFFTBasicTest},
	{"ChannelStream", GetChannelStreamTest},
	{"SpectrumBins", GetSpectrumBinsTest},
	{"MultiChannelChannels", GetMultiChannelChannelsTest},
	{"MathRounding", GetMathRoundingTest},
	{"ArrayIteration", GetArrayIterationTest},
	{"StringManipulation", GetStringManipulationTest},
	{"TimeArithmetic", GetTimeArithmeticTest},
	// Integration tests
	{"Integration::EEGPipeline", GetEEGPipelineIntegrationTest},
	{"Integration::FilterChain", GetFilterChainIntegrationTest},
	{"Integration::MultiChannelProcessing", GetMultiChannelProcessingIntegrationTest},
	{"Integration::ResamplingPipeline", GetResamplingPipelineIntegrationTest},
	{"Integration::StateMachineSignal", GetStateMachineSignalIntegrationTest},
	{"Integration::FeedbackLoop", GetFeedbackLoopIntegrationTest},
	{"Integration::DeviceSimulation", GetDeviceSimulationIntegrationTest},
	{"Integration::SpectralAnalysis", GetSpectralAnalysisIntegrationTest},
};

int main(int argc, char* argv[])
{
	// Colors
	const char* GREEN = "\033[32m";
	const char* RED   = "\033[31m";
	const char* BOLD  = "\033[1m";
	const char* DIM   = "\033[2m";
	const char* RESET = "\033[0m";

	if (!EngineInitializer::Init()) {
		std::cerr << RED << "Failed to initialize engine" << RESET << "\n";
		return 1;
	}

	int numTests = sizeof(tests) / sizeof(tests[0]);
	int totalPassed = 0;
	int totalFailed = 0;
	std::vector<const char*> failures;

	std::cout << "\n" << BOLD << "Running " << numTests << " test suites..." << RESET << "\n\n";

	for (int i = 0; i < numTests; i++) {
		Test* test = tests[i].create();
		if (!test) continue;

		test->Setup();
		bool ok = test->Run();

		totalPassed += test->GetNumTestCasesPassed();
		totalFailed += test->GetNumTestCasesFailed();

		if (!ok) failures.push_back(tests[i].name);
	}

	// Results
	std::cout << "\n" << DIM << "────────────────────────────────────────" << RESET << "\n";

	if (totalFailed == 0) {
		std::cout << GREEN << BOLD << "✓ " << totalPassed << " tests passed" << RESET << "\n";
	} else {
		std::cout << RED << BOLD << "✗ " << totalFailed << " failed" << RESET;
		std::cout << DIM << ", " << totalPassed << " passed" << RESET << "\n\n";
		for (auto name : failures) {
			std::cout << RED << "  • " << name << RESET << "\n";
		}
	}

	std::cout << "\n";

	EngineInitializer::Shutdown();
	return totalFailed == 0 ? 0 : 1;
}
