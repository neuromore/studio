/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** Bridge file that registers all legacy tests with Catch2
** This allows running existing tests through the Catch2 framework
** while maintaining full backward compatibility.
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/Core/Test.h>
#include <Engine/Core/TestCompat.h>

// Forward declarations for all legacy test getters
// Core tests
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
extern Test* GetMathEdgeCasesTest();
extern Test* GetArrayOperationsTest();
extern Test* GetStringOperationsTest();
extern Test* GetColorOperationsTest();
extern Test* GetJSONOperationsTest();
extern Test* GetTimeOperationsTest();
extern Test* GetVectorOperationsTest();
extern Test* GetComplexOperationsTest();
extern Test* GetMathPowerTest();
extern Test* GetMathClampingTest();
extern Test* GetMathRandomTest();
extern Test* GetMathValidationTest();
extern Test* GetMathFModTest();
extern Test* GetMathLog2Test();
extern Test* GetMathPowerOfTwoTest();
extern Test* GetSwapTest();
extern Test* GetMathAbsCeilFloorTest();
extern Test* GetMathExpLogTest();
extern Test* GetMathATan2Test();
extern Test* GetMathSignTest();
extern Test* GetMathMiscTest();
extern Test* GetArrayCapacityTest();
extern Test* GetStringSearchTest();
extern Test* GetColorComponentsTest();
extern Test* GetMathRoundingTest();
extern Test* GetArrayIterationTest();
extern Test* GetStringManipulationTest();
extern Test* GetTimeArithmeticTest();
extern Test* GetMathTrigonometryTest();
extern Test* GetArraySortingTest();
extern Test* GetStringFormattingTest();

// DSP tests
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
extern Test* GetFFTValuesTest();
extern Test* GetFilterValuesTest();
extern Test* GetChannelOperationsTest();
extern Test* GetHRVExtendedValuesTest();
extern Test* GetSpectrumValuesTest();
extern Test* GetMultiChannelValuesTest();
extern Test* GetChannelBufferTest();
extern Test* GetWindowValuesTest();
extern Test* GetHistogramValuesTest();
extern Test* GetFilterDesignTest();
extern Test* GetFFTProcessingTest();
extern Test* GetChannelSyncTest();
extern Test* GetSpectrumAnalysisTest();
extern Test* GetChannelTimingTest();
extern Test* GetMultiChannelOpsTest();
extern Test* GetChannelReaderOpsTest();
extern Test* GetClockGeneratorOpsTest();
extern Test* GetEpochOperationsTest();
extern Test* GetFilterGeneratorOpsTest();
extern Test* GetHistogramOperationsTest();
extern Test* GetSpectrumStatisticsTest();
extern Test* GetWindowOperationsTest();
extern Test* GetFrequencyBandOperationsTest();
extern Test* GetFFTBasicTest();
extern Test* GetChannelStreamTest();
extern Test* GetSpectrumBinsTest();
extern Test* GetMultiChannelChannelsTest();

// Graph node tests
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

// State machine tests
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

// Integration tests
extern Test* GetEEGPipelineIntegrationTest();
extern Test* GetFilterChainIntegrationTest();
extern Test* GetMultiChannelProcessingIntegrationTest();
extern Test* GetResamplingPipelineIntegrationTest();
extern Test* GetStateMachineSignalIntegrationTest();
extern Test* GetFeedbackLoopIntegrationTest();
extern Test* GetDeviceSimulationIntegrationTest();
extern Test* GetSpectralAnalysisIntegrationTest();

// =============================================================================
// CORE TESTS
// =============================================================================

REGISTER_LEGACY_TEST_DETAILED(GetMathBasicTest, "Core::Math Basic", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathExtendedTest, "Core::Math Extended", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathHyperbolicTest, "Core::Math Hyperbolic", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathLogarithmsTest, "Core::Math Logarithms", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathAngleConversionTest, "Core::Math Angle Conversion", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathInterpolationTest, "Core::Math Interpolation", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathEdgeCasesTest, "Core::Math Edge Cases", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathPowerTest, "Core::Math Power", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathClampingTest, "Core::Math Clamping", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathRandomTest, "Core::Math Random", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathValidationTest, "Core::Math Validation", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathFModTest, "Core::Math FMod", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathLog2Test, "Core::Math Log2", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathPowerOfTwoTest, "Core::Math Power of Two", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathAbsCeilFloorTest, "Core::Math Abs/Ceil/Floor", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathExpLogTest, "Core::Math Exp/Log", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathATan2Test, "Core::Math ATan2", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathSignTest, "Core::Math Sign", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathMiscTest, "Core::Math Misc", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathRoundingTest, "Core::Math Rounding", "[core][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMathTrigonometryTest, "Core::Math Trigonometry", "[core][math]")

REGISTER_LEGACY_TEST_DETAILED(GetComplexMathTest, "Core::ComplexMath", "[core][math][complex]")
REGISTER_LEGACY_TEST_DETAILED(GetComplexMathExtendedTest, "Core::ComplexMath Extended", "[core][math][complex]")
REGISTER_LEGACY_TEST_DETAILED(GetComplexOperationsTest, "Core::Complex Operations", "[core][math][complex]")

REGISTER_LEGACY_TEST_DETAILED(GetArrayTest, "Core::Array", "[core][array]")
REGISTER_LEGACY_TEST_DETAILED(GetArrayExtendedTest, "Core::Array Extended", "[core][array]")
REGISTER_LEGACY_TEST_DETAILED(GetArrayOperationsTest, "Core::Array Operations", "[core][array]")
REGISTER_LEGACY_TEST_DETAILED(GetArrayCapacityTest, "Core::Array Capacity", "[core][array]")
REGISTER_LEGACY_TEST_DETAILED(GetArrayIterationTest, "Core::Array Iteration", "[core][array]")
REGISTER_LEGACY_TEST_DETAILED(GetArraySortingTest, "Core::Array Sorting", "[core][array]")

REGISTER_LEGACY_TEST_DETAILED(GetStringTest, "Core::String", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringExtendedTest, "Core::String Extended", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringOperationsTest, "Core::String Operations", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringCharacterTest, "Core::String Character", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringCharacterExtendedTest, "Core::String Character Extended", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringIteratorTest, "Core::String Iterator", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringIteratorExtendedTest, "Core::String Iterator Extended", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringSearchTest, "Core::String Search", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringManipulationTest, "Core::String Manipulation", "[core][string]")
REGISTER_LEGACY_TEST_DETAILED(GetStringFormattingTest, "Core::String Formatting", "[core][string]")

REGISTER_LEGACY_TEST_DETAILED(GetColorTest, "Core::Color", "[core][color]")
REGISTER_LEGACY_TEST_DETAILED(GetColorExtendedTest, "Core::Color Extended", "[core][color]")
REGISTER_LEGACY_TEST_DETAILED(GetColorOperationsTest, "Core::Color Operations", "[core][color]")
REGISTER_LEGACY_TEST_DETAILED(GetColorComponentsTest, "Core::Color Components", "[core][color]")

REGISTER_LEGACY_TEST_DETAILED(GetTimeTest, "Core::Time", "[core][time]")
REGISTER_LEGACY_TEST_DETAILED(GetTimeExtendedTest, "Core::Time Extended", "[core][time]")
REGISTER_LEGACY_TEST_DETAILED(GetTimeOperationsTest, "Core::Time Operations", "[core][time]")
REGISTER_LEGACY_TEST_DETAILED(GetTimeArithmeticTest, "Core::Time Arithmetic", "[core][time]")

REGISTER_LEGACY_TEST_DETAILED(GetVectorTest, "Core::Vector", "[core][vector]")
REGISTER_LEGACY_TEST_DETAILED(GetVectorExtendedTest, "Core::Vector Extended", "[core][vector]")
REGISTER_LEGACY_TEST_DETAILED(GetVectorOperationsTest, "Core::Vector Operations", "[core][vector]")

REGISTER_LEGACY_TEST_DETAILED(GetTimerTest, "Core::Timer", "[core][timer]")
REGISTER_LEGACY_TEST_DETAILED(GetTimerExtendedTest, "Core::Timer Extended", "[core][timer]")

REGISTER_LEGACY_TEST_DETAILED(GetCounterTest, "Core::Counter", "[core][counter]")
REGISTER_LEGACY_TEST_DETAILED(GetCounterExtendedTest, "Core::Counter Extended", "[core][counter]")

REGISTER_LEGACY_TEST_DETAILED(GetVersionTest, "Core::Version", "[core][version]")
REGISTER_LEGACY_TEST_DETAILED(GetVersionExtendedTest, "Core::Version Extended", "[core][version]")

REGISTER_LEGACY_TEST_DETAILED(GetAABBTest, "Core::AABB", "[core][aabb]")
REGISTER_LEGACY_TEST_DETAILED(GetAABBExtendedTest, "Core::AABB Extended", "[core][aabb]")

REGISTER_LEGACY_TEST_DETAILED(GetFpsCounterTest, "Core::FpsCounter", "[core][fps]")
REGISTER_LEGACY_TEST_DETAILED(GetFpsCounterExtendedTest, "Core::FpsCounter Extended", "[core][fps]")

REGISTER_LEGACY_TEST_DETAILED(GetByteArrayTest, "Core::ByteArray", "[core][bytearray]")
REGISTER_LEGACY_TEST_DETAILED(GetByteArrayExtendedTest, "Core::ByteArray Extended", "[core][bytearray]")

REGISTER_LEGACY_TEST_DETAILED(GetMemoryFileTest, "Core::MemoryFile", "[core][file]")
REGISTER_LEGACY_TEST_DETAILED(GetMemoryFileExtendedTest, "Core::MemoryFile Extended", "[core][file]")

REGISTER_LEGACY_TEST_DETAILED(GetJsonTest, "Core::JSON", "[core][json]")
REGISTER_LEGACY_TEST_DETAILED(GetJsonExtendedTest, "Core::JSON Extended", "[core][json]")
REGISTER_LEGACY_TEST_DETAILED(GetJSONOperationsTest, "Core::JSON Operations", "[core][json]")

REGISTER_LEGACY_TEST_DETAILED(GetAttributesTest, "Core::Attributes", "[core][attributes]")
REGISTER_LEGACY_TEST_DETAILED(GetAttributesExtendedTest, "Core::Attributes Extended", "[core][attributes]")
REGISTER_LEGACY_TEST_DETAILED(GetAttributeTypesTest, "Core::Attribute Types", "[core][attributes]")
REGISTER_LEGACY_TEST_DETAILED(GetAttributeSettingsTest, "Core::Attribute Settings", "[core][attributes]")
REGISTER_LEGACY_TEST_DETAILED(GetAttributeSetTest, "Core::Attribute Set", "[core][attributes]")
REGISTER_LEGACY_TEST_DETAILED(GetAttributeTextTest, "Core::Attribute Text", "[core][attributes]")
REGISTER_LEGACY_TEST_DETAILED(GetAttributeStringArrayTest, "Core::Attribute StringArray", "[core][attributes]")
REGISTER_LEGACY_TEST_DETAILED(GetAttributeFactoryTest, "Core::Attribute Factory", "[core][attributes]")

REGISTER_LEGACY_TEST_DETAILED(GetEventManagerTest, "Core::EventManager", "[core][events]")
REGISTER_LEGACY_TEST_DETAILED(GetEventManagerExtendedTest, "Core::EventManager Extended", "[core][events]")
REGISTER_LEGACY_TEST_DETAILED(GetEventSourceTest, "Core::EventSource", "[core][events]")
REGISTER_LEGACY_TEST_DETAILED(GetEventHandlerTest, "Core::EventHandler", "[core][events]")

REGISTER_LEGACY_TEST_DETAILED(GetLogManagerTest, "Core::LogManager", "[core][log]")
REGISTER_LEGACY_TEST_DETAILED(GetLogManagerExtendedTest, "Core::LogManager Extended", "[core][log]")

REGISTER_LEGACY_TEST_DETAILED(GetThreadTest, "Core::Thread", "[core][thread]")
REGISTER_LEGACY_TEST_DETAILED(GetThreadExtendedTest, "Core::Thread Extended", "[core][thread]")

REGISTER_LEGACY_TEST_DETAILED(GetMutexTest, "Core::Mutex", "[core][mutex]")
REGISTER_LEGACY_TEST_DETAILED(GetMutexExtendedTest, "Core::Mutex Extended", "[core][mutex]")

REGISTER_LEGACY_TEST_DETAILED(GetSwapTest, "Core::Swap", "[core][swap]")

// =============================================================================
// DSP TESTS
// =============================================================================

REGISTER_LEGACY_TEST_DETAILED(GetFilterTest, "DSP::Filter", "[dsp][filter]")
REGISTER_LEGACY_TEST_DETAILED(GetFilterExtendedTest, "DSP::Filter Extended", "[dsp][filter]")
REGISTER_LEGACY_TEST_DETAILED(GetFilterValuesTest, "DSP::Filter Values", "[dsp][filter]")
REGISTER_LEGACY_TEST_DETAILED(GetFilterDesignTest, "DSP::Filter Design", "[dsp][filter]")
REGISTER_LEGACY_TEST_DETAILED(GetFilterGeneratorTest, "DSP::FilterGenerator", "[dsp][filter]")
REGISTER_LEGACY_TEST_DETAILED(GetFilterGeneratorOpsTest, "DSP::FilterGenerator Ops", "[dsp][filter]")

REGISTER_LEGACY_TEST_DETAILED(GetSpectrumTest, "DSP::Spectrum", "[dsp][spectrum]")
REGISTER_LEGACY_TEST_DETAILED(GetSpectrumExtendedTest, "DSP::Spectrum Extended", "[dsp][spectrum]")
REGISTER_LEGACY_TEST_DETAILED(GetSpectrumValuesTest, "DSP::Spectrum Values", "[dsp][spectrum]")
REGISTER_LEGACY_TEST_DETAILED(GetSpectrumAnalysisTest, "DSP::Spectrum Analysis", "[dsp][spectrum]")
REGISTER_LEGACY_TEST_DETAILED(GetSpectrumStatisticsTest, "DSP::Spectrum Statistics", "[dsp][spectrum]")
REGISTER_LEGACY_TEST_DETAILED(GetSpectrumBinsTest, "DSP::Spectrum Bins", "[dsp][spectrum]")
REGISTER_LEGACY_TEST_DETAILED(GetSpectrumAnalyzerSettingsTest, "DSP::SpectrumAnalyzerSettings", "[dsp][spectrum]")

REGISTER_LEGACY_TEST_DETAILED(GetWindowFunctionTest, "DSP::WindowFunction", "[dsp][window]")
REGISTER_LEGACY_TEST_DETAILED(GetWindowFunctionExtendedTest, "DSP::WindowFunction Extended", "[dsp][window]")
REGISTER_LEGACY_TEST_DETAILED(GetWindowValuesTest, "DSP::Window Values", "[dsp][window]")
REGISTER_LEGACY_TEST_DETAILED(GetWindowOperationsTest, "DSP::Window Operations", "[dsp][window]")

REGISTER_LEGACY_TEST_DETAILED(GetFFTTest, "DSP::FFT", "[dsp][fft]")
REGISTER_LEGACY_TEST_DETAILED(GetFFTExtendedTest, "DSP::FFT Extended", "[dsp][fft]")
REGISTER_LEGACY_TEST_DETAILED(GetFFTValuesTest, "DSP::FFT Values", "[dsp][fft]")
REGISTER_LEGACY_TEST_DETAILED(GetFFTProcessingTest, "DSP::FFT Processing", "[dsp][fft]")
REGISTER_LEGACY_TEST_DETAILED(GetFFTBasicTest, "DSP::FFT Basic", "[dsp][fft]")

REGISTER_LEGACY_TEST_DETAILED(GetHistogramTest, "DSP::Histogram", "[dsp][histogram]")
REGISTER_LEGACY_TEST_DETAILED(GetHistogramExtendedTest, "DSP::Histogram Extended", "[dsp][histogram]")
REGISTER_LEGACY_TEST_DETAILED(GetHistogramValuesTest, "DSP::Histogram Values", "[dsp][histogram]")
REGISTER_LEGACY_TEST_DETAILED(GetHistogramOperationsTest, "DSP::Histogram Operations", "[dsp][histogram]")

REGISTER_LEGACY_TEST_DETAILED(GetFrequencyBandTest, "DSP::FrequencyBand", "[dsp][frequency]")
REGISTER_LEGACY_TEST_DETAILED(GetFrequencyBandExtendedTest, "DSP::FrequencyBand Extended", "[dsp][frequency]")
REGISTER_LEGACY_TEST_DETAILED(GetFrequencyBandOperationsTest, "DSP::FrequencyBand Operations", "[dsp][frequency]")

REGISTER_LEGACY_TEST_DETAILED(GetChannelTest, "DSP::Channel", "[dsp][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelExtendedTest, "DSP::Channel Extended", "[dsp][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelBaseTest, "DSP::ChannelBase", "[dsp][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelOperationsTest, "DSP::Channel Operations", "[dsp][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelBufferTest, "DSP::Channel Buffer", "[dsp][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelSyncTest, "DSP::Channel Sync", "[dsp][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelTimingTest, "DSP::Channel Timing", "[dsp][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelStreamTest, "DSP::Channel Stream", "[dsp][channel]")

REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelTest, "DSP::MultiChannel", "[dsp][multichannel]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelExtendedTest, "DSP::MultiChannel Extended", "[dsp][multichannel]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelValuesTest, "DSP::MultiChannel Values", "[dsp][multichannel]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelOpsTest, "DSP::MultiChannel Ops", "[dsp][multichannel]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelChannelsTest, "DSP::MultiChannel Channels", "[dsp][multichannel]")

REGISTER_LEGACY_TEST_DETAILED(GetChannelReaderTest, "DSP::ChannelReader", "[dsp][reader]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelReaderExtendedTest, "DSP::ChannelReader Extended", "[dsp][reader]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelReaderOpsTest, "DSP::ChannelReader Ops", "[dsp][reader]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelReaderTest, "DSP::MultiChannelReader", "[dsp][reader]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelReaderExtendedTest, "DSP::MultiChannelReader Extended", "[dsp][reader]")

REGISTER_LEGACY_TEST_DETAILED(GetEpochTest, "DSP::Epoch", "[dsp][epoch]")
REGISTER_LEGACY_TEST_DETAILED(GetEpochExtendedTest, "DSP::Epoch Extended", "[dsp][epoch]")
REGISTER_LEGACY_TEST_DETAILED(GetEpochOperationsTest, "DSP::Epoch Operations", "[dsp][epoch]")

REGISTER_LEGACY_TEST_DETAILED(GetClockGeneratorTest, "DSP::ClockGenerator", "[dsp][clock]")
REGISTER_LEGACY_TEST_DETAILED(GetClockGeneratorExtendedTest, "DSP::ClockGenerator Extended", "[dsp][clock]")
REGISTER_LEGACY_TEST_DETAILED(GetClockGeneratorOpsTest, "DSP::ClockGenerator Ops", "[dsp][clock]")

REGISTER_LEGACY_TEST_DETAILED(GetResampleProcessorTest, "DSP::ResampleProcessor", "[dsp][processor]")
REGISTER_LEGACY_TEST_DETAILED(GetResampleProcessorExtendedTest, "DSP::ResampleProcessor Extended", "[dsp][processor]")

REGISTER_LEGACY_TEST_DETAILED(GetStatisticsProcessorTest, "DSP::StatisticsProcessor", "[dsp][processor]")
REGISTER_LEGACY_TEST_DETAILED(GetStatisticsProcessorExtendedTest, "DSP::StatisticsProcessor Extended", "[dsp][processor]")
REGISTER_LEGACY_TEST_DETAILED(GetStatisticsProcessorValuesTest, "DSP::StatisticsProcessor Values", "[dsp][processor]")

REGISTER_LEGACY_TEST_DETAILED(GetFFTProcessorTest, "DSP::FFTProcessor", "[dsp][processor]")
REGISTER_LEGACY_TEST_DETAILED(GetFFTProcessorExtendedTest, "DSP::FFTProcessor Extended", "[dsp][processor]")

REGISTER_LEGACY_TEST_DETAILED(GetLinearFilterProcessorTest, "DSP::LinearFilterProcessor", "[dsp][processor]")
REGISTER_LEGACY_TEST_DETAILED(GetLinearFilterProcessorExtendedTest, "DSP::LinearFilterProcessor Extended", "[dsp][processor]")

REGISTER_LEGACY_TEST_DETAILED(GetHrvProcessorTest, "DSP::HrvProcessor", "[dsp][processor][hrv]")
REGISTER_LEGACY_TEST_DETAILED(GetHrvProcessorExtendedTest, "DSP::HrvProcessor Extended", "[dsp][processor][hrv]")
REGISTER_LEGACY_TEST_DETAILED(GetHrvTimeDomainTest, "DSP::HrvTimeDomain", "[dsp][hrv]")
REGISTER_LEGACY_TEST_DETAILED(GetHRVExtendedValuesTest, "DSP::HRV Extended Values", "[dsp][hrv]")

// =============================================================================
// GRAPH NODE TESTS
// =============================================================================

REGISTER_LEGACY_TEST_DETAILED(GetPortTest, "Graph::Port", "[graph][port]")
REGISTER_LEGACY_TEST_DETAILED(GetPortExtendedTest, "Graph::Port Extended", "[graph][port]")
REGISTER_LEGACY_TEST_DETAILED(GetConnectionTest, "Graph::Connection", "[graph][connection]")
REGISTER_LEGACY_TEST_DETAILED(GetConnectionExtendedTest, "Graph::Connection Extended", "[graph][connection]")

// Math nodes
REGISTER_LEGACY_TEST_DETAILED(GetMath1NodeTest, "Graph::Math1Node", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMath1NodeExtendedTest, "Graph::Math1Node Extended", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMath1NodeBehaviorTest, "Graph::Math1Node Behavior", "[graph][node][math][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetMath2NodeTest, "Graph::Math2Node", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMath2NodeExtendedTest, "Graph::Math2Node Extended", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetMath2NodeBehaviorTest, "Graph::Math2Node Behavior", "[graph][node][math][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetPairwiseMathNodeTest, "Graph::PairwiseMathNode", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetPairwiseMathNodeExtendedTest, "Graph::PairwiseMathNode Extended", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetPairwiseMathNodeBehaviorTest, "Graph::PairwiseMathNode Behavior", "[graph][node][math][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelMathNodeTest, "Graph::ChannelMathNode", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelMathNodeExtendedTest, "Graph::ChannelMathNode Extended", "[graph][node][math]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelMathNodeBehaviorTest, "Graph::ChannelMathNode Behavior", "[graph][node][math][behavior]")

// Logic nodes
REGISTER_LEGACY_TEST_DETAILED(GetCompareNodeTest, "Graph::CompareNode", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetCompareNodeExtendedTest, "Graph::CompareNode Extended", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetCompareNodeBehaviorTest, "Graph::CompareNode Behavior", "[graph][node][logic][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetLogicNodeTest, "Graph::LogicNode", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetLogicNodeExtendedTest, "Graph::LogicNode Extended", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetLogicNodeBehaviorTest, "Graph::LogicNode Behavior", "[graph][node][logic][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetThresholdNodeTest, "Graph::ThresholdNode", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetThresholdNodeExtendedTest, "Graph::ThresholdNode Extended", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetThresholdNodeBehaviorTest, "Graph::ThresholdNode Behavior", "[graph][node][logic][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetAutoThresholdNodeTest, "Graph::AutoThresholdNode", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetAutoThresholdNodeExtendedTest, "Graph::AutoThresholdNode Extended", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetAutoThresholdNodeBehaviorTest, "Graph::AutoThresholdNode Behavior", "[graph][node][logic][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetSwitchNodeTest, "Graph::SwitchNode", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetSwitchNodeExtendedTest, "Graph::SwitchNode Extended", "[graph][node][logic]")
REGISTER_LEGACY_TEST_DETAILED(GetSwitchNodeBehaviorTest, "Graph::SwitchNode Behavior", "[graph][node][logic][behavior]")

// Control nodes
REGISTER_LEGACY_TEST_DETAILED(GetSmoothNodeTest, "Graph::SmoothNode", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetSmoothNodeExtendedTest, "Graph::SmoothNode Extended", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetSmoothNodeBehaviorTest, "Graph::SmoothNode Behavior", "[graph][node][control][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetDelayNodeTest, "Graph::DelayNode", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetDelayNodeExtendedTest, "Graph::DelayNode Extended", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetDelayNodeBehaviorTest, "Graph::DelayNode Behavior", "[graph][node][control][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetRemapNodeTest, "Graph::RemapNode", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetRemapNodeExtendedTest, "Graph::RemapNode Extended", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetRemapNodeBehaviorTest, "Graph::RemapNode Behavior", "[graph][node][control][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetFreezeNodeTest, "Graph::FreezeNode", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetFreezeNodeExtendedTest, "Graph::FreezeNode Extended", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetFreezeNodeBehaviorTest, "Graph::FreezeNode Behavior", "[graph][node][control][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetSampleGateNodeTest, "Graph::SampleGateNode", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetSampleGateNodeExtendedTest, "Graph::SampleGateNode Extended", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetSampleGateNodeBehaviorTest, "Graph::SampleGateNode Behavior", "[graph][node][control][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetIntegralNodeTest, "Graph::IntegralNode", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetIntegralNodeExtendedTest, "Graph::IntegralNode Extended", "[graph][node][control]")
REGISTER_LEGACY_TEST_DETAILED(GetIntegralNodeBehaviorTest, "Graph::IntegralNode Behavior", "[graph][node][control][behavior]")

// Signal generator nodes
REGISTER_LEGACY_TEST_DETAILED(GetOscillatorNodeTest, "Graph::OscillatorNode", "[graph][node][signal]")
REGISTER_LEGACY_TEST_DETAILED(GetOscillatorNodeExtendedTest, "Graph::OscillatorNode Extended", "[graph][node][signal]")
REGISTER_LEGACY_TEST_DETAILED(GetOscillatorNodeBehaviorTest, "Graph::OscillatorNode Behavior", "[graph][node][signal][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetSignalGeneratorNodeTest, "Graph::SignalGeneratorNode", "[graph][node][signal]")
REGISTER_LEGACY_TEST_DETAILED(GetSignalGeneratorNodeExtendedTest, "Graph::SignalGeneratorNode Extended", "[graph][node][signal]")
REGISTER_LEGACY_TEST_DETAILED(GetSignalGeneratorNodeBehaviorTest, "Graph::SignalGeneratorNode Behavior", "[graph][node][signal][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetWaveformNodeTest, "Graph::WaveformNode", "[graph][node][signal]")
REGISTER_LEGACY_TEST_DETAILED(GetWaveformNodeExtendedTest, "Graph::WaveformNode Extended", "[graph][node][signal]")
REGISTER_LEGACY_TEST_DETAILED(GetWaveformNodeBehaviorTest, "Graph::WaveformNode Behavior", "[graph][node][signal][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetToneGeneratorNodeTest, "Graph::ToneGeneratorNode", "[graph][node][signal]")
REGISTER_LEGACY_TEST_DETAILED(GetToneGeneratorNodeExtendedTest, "Graph::ToneGeneratorNode Extended", "[graph][node][signal]")

// Statistics nodes
REGISTER_LEGACY_TEST_DETAILED(GetStatisticsNodeTest, "Graph::StatisticsNode", "[graph][node][statistics]")
REGISTER_LEGACY_TEST_DETAILED(GetStatisticsNodeExtendedTest, "Graph::StatisticsNode Extended", "[graph][node][statistics]")
REGISTER_LEGACY_TEST_DETAILED(GetStatisticsNodeBehaviorTest, "Graph::StatisticsNode Behavior", "[graph][node][statistics][behavior]")

// DSP nodes
REGISTER_LEGACY_TEST_DETAILED(GetFFTNodeTest, "Graph::FFTNode", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetFFTNodeExtendedTest, "Graph::FFTNode Extended", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetFFTNodeBehaviorTest, "Graph::FFTNode Behavior", "[graph][node][dsp][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetFrequencyBandNodeTest, "Graph::FrequencyBandNode", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetFrequencyBandNodeExtendedTest, "Graph::FrequencyBandNode Extended", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetFrequencyBandNodeBehaviorTest, "Graph::FrequencyBandNode Behavior", "[graph][node][dsp][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetLinearFilterNodeTest, "Graph::LinearFilterNode", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetLinearFilterNodeExtendedTest, "Graph::LinearFilterNode Extended", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetLinearFilterNodeBehaviorTest, "Graph::LinearFilterNode Behavior", "[graph][node][dsp][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetBiquadFilterNodeTest, "Graph::BiquadFilterNode", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetBiquadFilterNodeExtendedTest, "Graph::BiquadFilterNode Extended", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetBiquadFilterNodeBehaviorTest, "Graph::BiquadFilterNode Behavior", "[graph][node][dsp][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetResampleNodeTest, "Graph::ResampleNode", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetResampleNodeExtendedTest, "Graph::ResampleNode Extended", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetResampleNodeBehaviorTest, "Graph::ResampleNode Behavior", "[graph][node][dsp][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetBinSelectorNodeTest, "Graph::BinSelectorNode", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetBinSelectorNodeExtendedTest, "Graph::BinSelectorNode Extended", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetBinSelectorNodeBehaviorTest, "Graph::BinSelectorNode Behavior", "[graph][node][dsp][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetDominantFrequencyNodeTest, "Graph::DominantFrequencyNode", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetDominantFrequencyNodeExtendedTest, "Graph::DominantFrequencyNode Extended", "[graph][node][dsp]")
REGISTER_LEGACY_TEST_DETAILED(GetDominantFrequencyNodeBehaviorTest, "Graph::DominantFrequencyNode Behavior", "[graph][node][dsp][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetHrvNodeTest, "Graph::HrvNode", "[graph][node][dsp][hrv]")
REGISTER_LEGACY_TEST_DETAILED(GetHrvNodeExtendedTest, "Graph::HrvNode Extended", "[graph][node][dsp][hrv]")
REGISTER_LEGACY_TEST_DETAILED(GetHrvNodeBehaviorTest, "Graph::HrvNode Behavior", "[graph][node][dsp][hrv][behavior]")

// Channel nodes
REGISTER_LEGACY_TEST_DETAILED(GetChannelSelectorNodeTest, "Graph::ChannelSelectorNode", "[graph][node][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelSelectorNodeExtendedTest, "Graph::ChannelSelectorNode Extended", "[graph][node][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelSelectorNodeBehaviorTest, "Graph::ChannelSelectorNode Behavior", "[graph][node][channel][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelMergerNodeTest, "Graph::ChannelMergerNode", "[graph][node][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelMergerNodeExtendedTest, "Graph::ChannelMergerNode Extended", "[graph][node][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelMergerNodeBehaviorTest, "Graph::ChannelMergerNode Behavior", "[graph][node][channel][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelTransposerNodeTest, "Graph::ChannelTransposerNode", "[graph][node][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelTransposerNodeExtendedTest, "Graph::ChannelTransposerNode Extended", "[graph][node][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelTransposerNodeBehaviorTest, "Graph::ChannelTransposerNode Behavior", "[graph][node][channel][behavior]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelInfoNodeTest, "Graph::ChannelInfoNode", "[graph][node][channel]")
REGISTER_LEGACY_TEST_DETAILED(GetChannelInfoNodeExtendedTest, "Graph::ChannelInfoNode Extended", "[graph][node][channel]")

// I/O nodes
REGISTER_LEGACY_TEST_DETAILED(GetParameterNodeTest, "Graph::ParameterNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetParameterNodeExtendedTest, "Graph::ParameterNode Extended", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiParameterNodeTest, "Graph::MultiParameterNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiParameterNodeExtendedTest, "Graph::MultiParameterNode Extended", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetCloudInputNodeTest, "Graph::CloudInputNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetCloudInputNodeExtendedTest, "Graph::CloudInputNode Extended", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetCloudOutputNodeTest, "Graph::CloudOutputNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetCloudOutputNodeExtendedTest, "Graph::CloudOutputNode Extended", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetOscInputNodeTest, "Graph::OscInputNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetOscInputNodeExtendedTest, "Graph::OscInputNode Extended", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetOscOutputNodeTest, "Graph::OscOutputNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetOscOutputNodeExtendedTest, "Graph::OscOutputNode Extended", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetFileReaderNodeTest, "Graph::FileReaderNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetFileReaderNodeExtendedTest, "Graph::FileReaderNode Extended", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetFileWriterNodeTest, "Graph::FileWriterNode", "[graph][node][io]")
REGISTER_LEGACY_TEST_DETAILED(GetFileWriterNodeExtendedTest, "Graph::FileWriterNode Extended", "[graph][node][io]")

// Info nodes
REGISTER_LEGACY_TEST_DETAILED(GetSessionInfoNodeTest, "Graph::SessionInfoNode", "[graph][node][info]")
REGISTER_LEGACY_TEST_DETAILED(GetSessionInfoNodeExtendedTest, "Graph::SessionInfoNode Extended", "[graph][node][info]")
REGISTER_LEGACY_TEST_DETAILED(GetSessionTimeNodeTest, "Graph::SessionTimeNode", "[graph][node][info]")
REGISTER_LEGACY_TEST_DETAILED(GetSessionTimeNodeExtendedTest, "Graph::SessionTimeNode Extended", "[graph][node][info]")
REGISTER_LEGACY_TEST_DETAILED(GetMetaInfoNodeTest, "Graph::MetaInfoNode", "[graph][node][info]")
REGISTER_LEGACY_TEST_DETAILED(GetMetaInfoNodeExtendedTest, "Graph::MetaInfoNode Extended", "[graph][node][info]")

// Misc nodes
REGISTER_LEGACY_TEST_DETAILED(GetPointsNodeTest, "Graph::PointsNode", "[graph][node][misc]")
REGISTER_LEGACY_TEST_DETAILED(GetPointsNodeExtendedTest, "Graph::PointsNode Extended", "[graph][node][misc]")
REGISTER_LEGACY_TEST_DETAILED(GetAnnotationNodeTest, "Graph::AnnotationNode", "[graph][node][misc]")
REGISTER_LEGACY_TEST_DETAILED(GetAnnotationNodeExtendedTest, "Graph::AnnotationNode Extended", "[graph][node][misc]")
REGISTER_LEGACY_TEST_DETAILED(GetViewNodeTest, "Graph::ViewNode", "[graph][node][misc]")
REGISTER_LEGACY_TEST_DETAILED(GetViewNodeExtendedTest, "Graph::ViewNode Extended", "[graph][node][misc]")
REGISTER_LEGACY_TEST_DETAILED(GetRenameNodeTest, "Graph::RenameNode", "[graph][node][misc]")
REGISTER_LEGACY_TEST_DETAILED(GetRenameNodeExtendedTest, "Graph::RenameNode Extended", "[graph][node][misc]")

// Feedback nodes
REGISTER_LEGACY_TEST_DETAILED(GetCustomFeedbackNodeTest, "Graph::CustomFeedbackNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetCustomFeedbackNodeExtendedTest, "Graph::CustomFeedbackNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetBodyFeedbackNodeTest, "Graph::BodyFeedbackNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetBodyFeedbackNodeExtendedTest, "Graph::BodyFeedbackNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetRecolorNodeTest, "Graph::RecolorNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetRecolorNodeExtendedTest, "Graph::RecolorNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetAVEColorNodeTest, "Graph::AVEColorNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetAVEColorNodeExtendedTest, "Graph::AVEColorNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetColorWheelNodeTest, "Graph::ColorWheelNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetColorWheelNodeExtendedTest, "Graph::ColorWheelNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetLoretaNodeTest, "Graph::LoretaNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetLoretaNodeExtendedTest, "Graph::LoretaNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetVolumeControlNodeTest, "Graph::VolumeControlNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetVolumeControlNodeExtendedTest, "Graph::VolumeControlNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetScreenBrightnessNodeTest, "Graph::ScreenBrightnessNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetScreenBrightnessNodeExtendedTest, "Graph::ScreenBrightnessNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetSpeedControlNodeTest, "Graph::SpeedControlNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetSpeedControlNodeExtendedTest, "Graph::SpeedControlNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetSunControlNodeTest, "Graph::SunControlNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetSunControlNodeExtendedTest, "Graph::SunControlNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetFogControlNodeTest, "Graph::FogControlNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetFogControlNodeExtendedTest, "Graph::FogControlNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetCloudsControlNodeTest, "Graph::CloudsControlNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetCloudsControlNodeExtendedTest, "Graph::CloudsControlNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetRainControlNodeTest, "Graph::RainControlNode", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetRainControlNodeExtendedTest, "Graph::RainControlNode Extended", "[graph][node][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetVignetteControlNodeTest, "Graph::VignetteControlNode", "[graph][node][feedback]")

// =============================================================================
// STATE MACHINE TESTS
// =============================================================================

REGISTER_LEGACY_TEST_DETAILED(GetEntryStateTest, "StateMachine::EntryState", "[statemachine][state]")
REGISTER_LEGACY_TEST_DETAILED(GetExitStateTest, "StateMachine::ExitState", "[statemachine][state]")
REGISTER_LEGACY_TEST_DETAILED(GetActionStateTest, "StateMachine::ActionState", "[statemachine][state]")
REGISTER_LEGACY_TEST_DETAILED(GetTimerStateTest, "StateMachine::TimerState", "[statemachine][state]")
REGISTER_LEGACY_TEST_DETAILED(GetSyncStateTest, "StateMachine::SyncState", "[statemachine][state]")
REGISTER_LEGACY_TEST_DETAILED(GetSwitchStateTest, "StateMachine::SwitchState", "[statemachine][state]")
REGISTER_LEGACY_TEST_DETAILED(GetStateTransitionTest, "StateMachine::StateTransition", "[statemachine][transition]")
REGISTER_LEGACY_TEST_DETAILED(GetTimeConditionTest, "StateMachine::TimeCondition", "[statemachine][condition]")
REGISTER_LEGACY_TEST_DETAILED(GetFeedbackConditionTest, "StateMachine::FeedbackCondition", "[statemachine][condition]")
REGISTER_LEGACY_TEST_DETAILED(GetButtonConditionTest, "StateMachine::ButtonCondition", "[statemachine][condition]")
REGISTER_LEGACY_TEST_DETAILED(GetAudioConditionTest, "StateMachine::AudioCondition", "[statemachine][condition]")
REGISTER_LEGACY_TEST_DETAILED(GetVideoConditionTest, "StateMachine::VideoCondition", "[statemachine][condition]")
REGISTER_LEGACY_TEST_DETAILED(GetClassifierTest, "StateMachine::Classifier", "[statemachine][classifier]")
REGISTER_LEGACY_TEST_DETAILED(GetStateMachineTest, "StateMachine::StateMachine", "[statemachine]")
REGISTER_LEGACY_TEST_DETAILED(GetActionsTest, "StateMachine::Actions", "[statemachine][actions]")
REGISTER_LEGACY_TEST_DETAILED(GetActionSetTest, "StateMachine::ActionSet", "[statemachine][actions]")

// =============================================================================
// INTEGRATION TESTS
// =============================================================================

REGISTER_LEGACY_TEST_DETAILED(GetEEGPipelineIntegrationTest, "Integration::EEGPipeline", "[integration][pipeline][eeg]")
REGISTER_LEGACY_TEST_DETAILED(GetFilterChainIntegrationTest, "Integration::FilterChain", "[integration][pipeline][filter]")
REGISTER_LEGACY_TEST_DETAILED(GetMultiChannelProcessingIntegrationTest, "Integration::MultiChannelProcessing", "[integration][pipeline][multichannel]")
REGISTER_LEGACY_TEST_DETAILED(GetResamplingPipelineIntegrationTest, "Integration::ResamplingPipeline", "[integration][pipeline][resample]")
REGISTER_LEGACY_TEST_DETAILED(GetStateMachineSignalIntegrationTest, "Integration::StateMachineSignal", "[integration][statemachine]")
REGISTER_LEGACY_TEST_DETAILED(GetFeedbackLoopIntegrationTest, "Integration::FeedbackLoop", "[integration][feedback]")
REGISTER_LEGACY_TEST_DETAILED(GetDeviceSimulationIntegrationTest, "Integration::DeviceSimulation", "[integration][device]")
REGISTER_LEGACY_TEST_DETAILED(GetSpectralAnalysisIntegrationTest, "Integration::SpectralAnalysis", "[integration][spectral]")
