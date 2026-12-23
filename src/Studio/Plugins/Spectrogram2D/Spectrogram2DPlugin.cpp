/****************************************************************************
**
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** Commercial License Usage
** Licensees holding valid commercial neuromore licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and neuromore. For licensing terms
** and conditions see https://neuromore.com/licensing. For further
** information use the contact form at https://neuromore.com/contact.
**
** neuromore Public License Usage
** Alternatively, this file may be used under the terms of the neuromore
** Public License version 1 as published by neuromore co with exceptions as 
** appearing in the file neuromore-class-exception.md included in the 
** packaging of this file. Please review the following information to 
** ensure the neuromore Public License requirements will be met: 
** https://neuromore.com/npl
**
****************************************************************************/

// include precompiled header
#include <Studio/Precompiled.h>

// include required headers
#include "Spectrogram2DPlugin.h"

using namespace Core;

// constructor
Spectrogram2DPlugin::Spectrogram2DPlugin() : Plugin(GetStaticTypeUuid())
{
	LogDetailedInfo("Constructing raw spectrum plugin ...");

	mChannelSelectionWidget	= NULL;
	mSpectrumWidget			= NULL;
}


// destructor
Spectrogram2DPlugin::~Spectrogram2DPlugin()
{
	LogDetailedInfo("Destructing raw spectrum plugin ...");
	
	// dealloc spectrum analyzers (simple solution)
	const uint32 numAnalyzers = mSpectrumAnalyzers.Size();
	for (uint32 i=0; i<numAnalyzers; ++i)
		delete mSpectrumAnalyzers[i];

	mSpectrumAnalyzers.Clear();
	mAverageSpectra.Clear();
}


// register attributes and create the default values
void Spectrogram2DPlugin::RegisterAttributes()
{
	// register base class attributes
	Plugin::RegisterAttributes();

	// multi view. The default comes from the branding.
	AttributeSettings* attributeSettings = RegisterAttribute("Multi View", "multiView", "", ATTRIBUTE_INTERFACETYPE_CHECKBOX);
	attributeSettings->SetDefaultValue(AttributeBool::Create(Branding::DefaultSpectrogramMultiView));

	// show zero Hz bin
	attributeSettings = RegisterAttribute("Show 0Hz Bin", "show0HzBin", "", Core::ATTRIBUTE_INTERFACETYPE_CHECKBOX);
	attributeSettings->SetDefaultValue(AttributeBool::Create(false));

	// average interval
	attributeSettings = RegisterAttribute("Average Interval", "averageInterval", "", ATTRIBUTE_INTERFACETYPE_FLOATSLIDER);
	attributeSettings->SetDefaultValue( AttributeFloat::Create(1.0f) );
	attributeSettings->SetMinValue( AttributeFloat::Create(0.0f) );
	attributeSettings->SetMaxValue( AttributeFloat::Create(10.0f) );

		// show zero Hz bin
	attributeSettings = RegisterAttribute("Horizontal View", "horizontalView", "", Core::ATTRIBUTE_INTERFACETYPE_CHECKBOX);
	attributeSettings->SetDefaultValue(AttributeBool::Create(true));

	// amplitude scaling. The default comes from the branding, see Branding.h.
	attributeSettings = RegisterAttribute("Auto Scale", "autoScale", "", Core::ATTRIBUTE_INTERFACETYPE_CHECKBOX);
	attributeSettings->SetDefaultValue(AttributeBool::Create(Branding::DefaultSpectrogramAutoScale));

	// fixed amplitude ceiling, only used while auto scaling is off. Delta artifacts run
	// well past 100 on some headsets, which flattens every other band when the scale
	// follows them; pinning the ceiling lets delta clip and keeps the rest readable.
	attributeSettings = RegisterAttribute("Max Amplitude", "maxAmplitude", "", ATTRIBUTE_INTERFACETYPE_FLOATSLIDER);
	attributeSettings->SetDefaultValue( AttributeFloat::Create(Branding::DefaultSpectrogramMaxAmplitude) );
	attributeSettings->SetMinValue( AttributeFloat::Create(1.0f) );
	attributeSettings->SetMaxValue( AttributeFloat::Create(200.0f) );

	// This plugin draws raw device channels, so nothing upstream removes electrode drift
	// or mains pickup the way a classifier's filters would. Both are suppressed here for
	// display. On by default: drift otherwise owns the scale, and covering both mains
	// frequencies means one build reads correctly in 50 Hz and 60 Hz regions.
	//
	// 0.75 Hz keeps low Delta activity visible. Zeroing bins is a brick wall, so the
	// display shows slightly less just below the cutoff than a gradual filter passes.
	attributeSettings = RegisterAttribute("High-Pass (Hz)", "highPassFreq", "", ATTRIBUTE_INTERFACETYPE_FLOATSLIDER);
	attributeSettings->SetDefaultValue( AttributeFloat::Create(0.75f) );
	attributeSettings->SetMinValue( AttributeFloat::Create(0.0f) );
	attributeSettings->SetMaxValue( AttributeFloat::Create(10.0f) );

	// mains notches are regional, so both defaults come from the branding.
	attributeSettings = RegisterAttribute("Notch 50 Hz", "notch50", "", Core::ATTRIBUTE_INTERFACETYPE_CHECKBOX);
	attributeSettings->SetDefaultValue(AttributeBool::Create(Branding::DefaultSpectrogramNotch50));

	attributeSettings = RegisterAttribute("Notch 60 Hz", "notch60", "", Core::ATTRIBUTE_INTERFACETYPE_CHECKBOX);
	attributeSettings->SetDefaultValue(AttributeBool::Create(Branding::DefaultSpectrogramNotch60));

	// create default attribute values
	CreateDefaultAttributeValues();
}


// called in case any of the attributes got changed
void Spectrogram2DPlugin::OnAttributeChanged(Property* property)
{
	const String& propertyInternalName = property->GetAttributeSettings()->GetInternalNameString();

	// color mapping
	if (propertyInternalName.IsEqual("averageInterval") == true)
		SetAverageInterval( property->AsFloat() );

	if (propertyInternalName.IsEqual("horizontalView") == true) {
		bool checked = GetBoolAttributeByName("horizontalView");
		mSpectrumWidget->SetHorizontalView(GetBoolAttributeByName("horizontalView"));
	}

	// multi view
	if (propertyInternalName.IsEqual("multiView") == true) {
		auto multiView = GetMultiView();
		enableHorizontalViewCheckbox(multiView);
		SetMultiView( multiView );
	}
}

void Spectrogram2DPlugin::enableHorizontalViewCheckbox(bool enable)
{
	if (mHorizontalViewCheckBox) {
		mHorizontalViewCheckBox->setEnabled(enable);
	}
}


// initialize the plugin
bool Spectrogram2DPlugin::Init()
{
	LogDetailedInfo("Initializing spectrogram plugin ...");

	QWidget*		mainWidget		= NULL;
	QHBoxLayout*	mainLayout		= NULL;
	CreateDockMainWidget( &mainWidget, &mainLayout );

	///////////////////////////////////////////////////////////////////////////
	// Toolbar (top-left)
	///////////////////////////////////////////////////////////////////////////

	Core::Array<QWidget*> toolbarWidgets;

	// init checkbox widget
	mChannelSelectionWidget = new ChannelMultiSelectionWidget(mainWidget);
	toolbarWidgets.Add(mChannelSelectionWidget);
	connect(mChannelSelectionWidget, SIGNAL(ChannelSelectionChanged()), this, SLOT(OnChannelSelectionChanged()));
	mChannelSelectionWidget->SetAutoSelectType((ChannelMultiSelectionWidget::AutoSelectType)Branding::DefaultAutoSelectType);
	mChannelSelectionWidget->SetShowNeuroChannelsOnly(true);
	mChannelSelectionWidget->Init();

	///////////////////////////////////////////////////////////////////////////
	// Settings
	///////////////////////////////////////////////////////////////////////////

	// create the attribute set grid widget 
	AttributeSetGridWidget* attributeSetGridWidget = new AttributeSetGridWidget( GetDockWidget() );
	attributeSetGridWidget->ReInit(this);

	PropertyManager* propertyManager = attributeSetGridWidget->GetPropertyManager();

	connect( propertyManager, SIGNAL(ValueChanged(Property*)), this, SLOT(OnAttributeChanged(Property*)) );

	SetSettingsWidget( attributeSetGridWidget );

	auto properties = propertyManager->GetProperties();

	for (uint32 i = 0; i < properties.Size(); ++i) {
		auto& property = properties[i];
		const auto& name = property->GetAttributeSettings()->GetInternalNameString();
		if (name.IsEqual("horizontalView") == true) {
			
			mHorizontalViewCheckBox = property->GetAttributeWidget();
			mHorizontalViewCheckBox->setEnabled(GetMultiView());
			break;
		}
	}



	///////////////////////////////////////////////////////////////////////////
	// Add render widget at the end
	///////////////////////////////////////////////////////////////////////////

	mSpectrumWidget = new Spectrogram2DWidget( this, mainWidget );
	
	///////////////////////////////////////////////////////////////////////////
	// Fill everything
	///////////////////////////////////////////////////////////////////////////
	FillLayouts(mainWidget, mainLayout, toolbarWidgets, "Settings", "Gear", mSpectrumWidget);

	// reinitialize
	ReInit();
	
	LogDetailedInfo("Spectrogram plugin successfully initialized");
	return true;
}


void Spectrogram2DPlugin::RealtimeUpdate()
{

	udpateSelectedChannels();
	// must always update spectrum analyzers
	const uint32 numAnalyzers = mSpectrumAnalyzers.Size();
	for (uint32 i = 0; i < numAnalyzers; ++i)
		mSpectrumAnalyzers[i]->Update();

	if (mSpectrumWidget != NULL && mSpectrumWidget->isVisible() == true)
		mSpectrumWidget->update();
}


void Spectrogram2DPlugin::ReInit()
{
	// clear channel list
	mChannels.Clear();

	// dealloc spectrum analyzers
	const uint32 numAnalyzers = mSpectrumAnalyzers.Size();
	for (uint32 i = 0; i < numAnalyzers; ++i)
		delete mSpectrumAnalyzers[i];
	mSpectrumAnalyzers.Clear();

	mAverageSpectra.Clear();

	Array<Channel<double>*> channels = mChannelSelectionWidget->GetSelectedChannels();
	const FFTProcessor::FFTSettings& settings = GetEngine()->GetSpectrumAnalyzerSettings()->GetFFTSettings();

	// put each channel in a separate chartform
	const int numSelected = channels.Size();
	for (int i = 0; i < numSelected; i++)
	{
		// get channel and create the spectrum analyzer, add it to waveform
		Channel<double>* channel = channels[i];
		FFTProcessor* analyzer = new FFTProcessor();

		// connect and configure FFT
		analyzer->SetInput(channel);
		analyzer->Setup(settings);
		analyzer->SetUseZeroPadding(true);
		analyzer->SetRemoveDC(true);
		analyzer->ReInit();

		// store everythin in the lists
		mChannels.Add(channel);
		mSpectrumAnalyzers.Add(analyzer);
		mAverageSpectra.AddEmpty();
	}


	if (mSpectrumWidget != NULL)
	{
		if (mSpectrumElements.Size() != numSelected)
			mSpectrumElements.Resize(numSelected);

		for (int i = 0; i < numSelected; i++)
		{
			Channel<double>* channel = channels[i];

			mSpectrumElements[i] = Spectrogram2DWidget::SpectrumElement(channel->GetName(), channel->GetColor());
		}

		mSpectrumWidget->ReInit(mSpectrumElements);
	}

	// remember frequency resolution
	mNumBins = GetEngine()->GetSpectrumAnalyzerSettings()->GetNumFFTBins();

	// remember window shift
	mNumShiftSamples = GetEngine()->GetSpectrumAnalyzerSettings()->GetNumWindowShiftSamples();

	// remember window function
	mWindowFunctionType = GetEngine()->GetSpectrumAnalyzerSettings()->GetWindowFunction()->GetType();

	// set the current channel spectrum analyzer statistic size
	SetAverageInterval( GetAverageInterval() );

	SetMultiView( GetMultiView() );

	SetHorizontalView(GetHorizontalView());
	

	// hide the used checkbox
	mChannelSelectionWidget->SetShowUsedVisible(false);
}


void Spectrogram2DPlugin::UpdateInterface()
{
	// force reinit if FFT settings have changed
	SpectrumAnalyzerSettings* settings = GetEngine()->GetSpectrumAnalyzerSettings();
	if (settings->GetNumFFTBins() != mNumBins || settings->GetNumWindowShiftSamples() != mNumShiftSamples || settings->GetWindowFunction()->GetType() != mWindowFunctionType )
		ReInit();

	const uint32 numAnalyzers = mSpectrumAnalyzers.Size();

	Array<Spectrum*> mViewedSpectrums;
	mViewedSpectrums.Resize(numAnalyzers);

	// update spectrum analyzers and calculate averages
	for (uint32 i=0; i<numAnalyzers; ++i)
	{
		mSpectrumAnalyzers[i]->Update();

		// calculate average and (uses output channel spectrum directly)
		Channel<Spectrum>* spectra = mSpectrumAnalyzers[i]->GetOutput()->AsType<Spectrum>();
		spectra->CalculateAverage(&mAverageSpectra[i]);

		// mAverageSpectra is this plugin's own copy, rebuilt above on every update, so
		// filtering it here cannot affect anything else reading the analyzer output
		ApplyDisplayFilters(mAverageSpectra[i]);

		mSpectrumWidget->UpdateSpectrum(i, &mAverageSpectra[i]);
		mViewedSpectrums[i] = &mAverageSpectra[i];
	}
}


// Zero the bins the display filters remove. Done in the frequency domain rather than
// with a time-domain filter: the spectrum is already computed, so this is an exact
// brick wall with no transition band or ringing to reason about, and zeroed bins also
// drop out of Spectrum::CalcMaxBin, which stops auto scaling chasing drift and mains.
void Spectrogram2DPlugin::ApplyDisplayFilters(Spectrum& spectrum) const
{
	// mains bands, wide enough to cover the line and the drift either side of it
	const double notch50Min = 48.0, notch50Max = 52.0;
	const double notch60Min = 58.0, notch60Max = 62.0;

	const double highPass = GetHighPassFrequency();
	const bool   notch50  = GetNotch50();
	const bool   notch60  = GetNotch60();

	if (highPass <= 0.0 && notch50 == false && notch60 == false)
		return;

	const uint32 numBins = spectrum.GetNumBins();
	for (uint32 i = 0; i < numBins; ++i)
	{
		const double frequency = spectrum.CalcFrequency(i);

		const bool removed = (highPass > 0.0 && frequency < highPass)
		                  || (notch50 == true && frequency >= notch50Min && frequency <= notch50Max)
		                  || (notch60 == true && frequency >= notch60Min && frequency <= notch60Max);

		if (removed == true)
			spectrum.SetBin(i, Complex());
	}
}


void Spectrogram2DPlugin::OnChannelSelectionChanged()
{
	ReInit();
}


void Spectrogram2DPlugin::SetAverageInterval(double length)
{
	const uint32 numChannels = mChannels.Size();
	for (uint32 i = 0; i < numChannels; i++)
	{
		FFTProcessor* analyzer = mSpectrumAnalyzers[i];
		const uint32 sampleRate = analyzer->GetOutput()->GetSampleRate();
		
		uint32 numSamples = length * sampleRate;
		if (length == 0)
			numSamples = 1;

		// set buffer size of fft processor output channel to the number of samples we want to average
		ChannelBase* output = mSpectrumAnalyzers[i]->GetOutput();
		
		// resize the output channel which holds the samples for averaging
		output->Reset();
		output->Clear(true);					// deallocate, so SetBufferSize() will shrink the array
		output->SetBufferSize(numSamples);		// resize the buffer to the interval
		output->Reset();
	}
}

void Spectrogram2DPlugin::udpateSelectedChannels()
{
	if (auto classifier = GetEngine()->GetActiveClassifier(); classifier)
	{
		if (auto selector = classifier->FindMainChannelSelector(); selector)
		{
			auto channels = mChannelSelectionWidget->GetAvailableChannels();
			for (uint32 i = 0; i < channels.Size(); ++i)
			{
				auto channel = channels[i];
				mChannelSelectionWidget->SetChecked(channel, selector->IsChannelSelected(channel));
			}
		}
	}

}