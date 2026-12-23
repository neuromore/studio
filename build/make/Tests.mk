
include ../../deps/build/make/platforms/detect-host.mk

NAME       = Tests
INCDIR     = ../../deps/include/
TESTDIR    = ../../tests
SRCDIR     = ../../src
SRCDIRPRIV = ../../priv/src

# Initialize BRANDING early (needed for OBJDIR)
BRANDING_EXPLICIT := $(BRANDING)
ifeq ($(BRANDING),)
BRANDING = neuromore
endif

OBJDIR    := $(OBJDIR)/$(NAME)-$(BRANDING)
LIBDIRDEP  = ../../deps/build/make/$(LIBDIR)

################################################################################################

DEFINES   := $(DEFINES) \
             -DUNICODE \
             -D_SILENCE_ALL_CXX17_DEPRECATION_WARNINGS \
             -DUSE_CATCH2 \
             -DCATCH_AMALGAMATED_CUSTOM_MAIN
INCLUDES  := $(INCLUDES) \
             -I$(INCDIR) \
             -I$(INCDIR)/brainflow/utils \
             -I$(INCDIR)/brainflow/board_controller \
             -I$(SRCDIR) \
             -I$(SRCDIRPRIV) \
             -I$(TESTDIR)
CXXFLAGS  := $(CXXFLAGS) \
             -Wno-unknown-warning-option \
             -Wno-deprecated-declarations \
             -Wno-enum-compare-switch \
             -std=c++17
LINKFLAGS := $(LINKFLAGS)
LINKPATH  := $(LINKPATH)
LINKLIBS  := $(LINKLIBS)

# Catch2 amalgamated source
CATCH2_OBJ = catch2/catch_amalgamated.o

# Test source files (same as original Tests.mk, plus Catch2 files)
OBJS       = catch2_main.o \
             catch2_legacy_tests.o \
             catch2/test_example_native.o \
             unit/core/test_math_basic.o \
             unit/core/test_math_extended.o \
             unit/core/test_array.o \
             unit/core/test_string.o \
             unit/core/test_color.o \
             unit/core/test_time.o \
             unit/core/test_event_manager.o \
             unit/core/test_log_manager.o \
             unit/core/test_attributes.o \
             unit/core/test_counter.o \
             unit/core/test_timer.o \
             unit/core/test_json.o \
             unit/core/test_thread.o \
             unit/core/test_mutex.o \
             unit/graph/test_port.o \
             unit/graph/test_connection.o \
             unit/graph/test_math1_node.o \
             unit/graph/test_math1_node_behavior.o \
             unit/graph/test_math2_node.o \
             unit/graph/test_math2_node_behavior.o \
             unit/graph/test_compare_node.o \
             unit/graph/test_compare_node_behavior.o \
             unit/graph/test_logic_node.o \
             unit/graph/test_logic_node_behavior.o \
             unit/graph/test_threshold_node.o \
             unit/graph/test_smooth_node.o \
             unit/graph/test_delay_node.o \
             unit/graph/test_remap_node.o \
             unit/graph/test_freeze_node.o \
             unit/graph/test_switch_node.o \
             unit/graph/test_oscillator_node.o \
             unit/graph/test_signal_generator_node.o \
             unit/graph/test_channel_math_node.o \
             unit/graph/test_statistics_node.o \
             unit/graph/test_statistics_node_behavior.o \
             unit/graph/test_threshold_node_behavior.o \
             unit/graph/test_smooth_node_behavior.o \
             unit/graph/test_remap_node_behavior.o \
             unit/graph/test_channel_math_node_behavior.o \
             unit/graph/test_oscillator_node_behavior.o \
             unit/graph/test_integral_node_behavior.o \
             unit/graph/test_pairwise_math_node_behavior.o \
             unit/graph/test_delay_node_behavior.o \
             unit/graph/test_freeze_node_behavior.o \
             unit/graph/test_switch_node_behavior.o \
             unit/graph/test_signal_generator_node_behavior.o \
             unit/graph/test_waveform_node_behavior.o \
             unit/graph/test_sample_gate_node_behavior.o \
             unit/graph/test_channel_selector_node_behavior.o \
             unit/graph/test_channel_merger_node_behavior.o \
             unit/graph/test_resample_node_behavior.o \
             unit/graph/test_auto_threshold_node_behavior.o \
             unit/graph/test_fft_node_behavior.o \
             unit/graph/test_linear_filter_node_behavior.o \
             unit/graph/test_biquad_filter_node_behavior.o \
             unit/graph/test_dominant_frequency_node_behavior.o \
             unit/graph/test_frequency_band_node_behavior.o \
             unit/graph/test_bin_selector_node_behavior.o \
             unit/graph/test_channel_transposer_node_behavior.o \
             unit/graph/test_hrv_node_behavior.o \
             unit/graph/test_fft_node.o \
             unit/graph/test_integral_node.o \
             unit/graph/test_frequency_band_node.o \
             unit/graph/test_linear_filter_node.o \
             unit/graph/test_resample_node.o \
             unit/graph/test_hrv_node.o \
             unit/graph/test_channel_selector_node.o \
             unit/graph/test_channel_merger_node.o \
             unit/graph/test_channel_transposer_node.o \
             unit/graph/test_parameter_node.o \
             unit/graph/test_waveform_node.o \
             unit/graph/test_channel_info_node.o \
             unit/graph/test_session_info_node.o \
             unit/graph/test_session_time_node.o \
             unit/graph/test_points_node.o \
             unit/graph/test_annotation_node.o \
             unit/graph/test_meta_info_node.o \
             unit/graph/test_view_node.o \
             unit/graph/test_custom_feedback_node.o \
             unit/graph/test_body_feedback_node.o \
             unit/graph/test_auto_threshold_node.o \
             unit/graph/test_bin_selector_node.o \
             unit/graph/test_biquad_filter_node.o \
             unit/graph/test_dominant_frequency_node.o \
             unit/graph/test_tone_generator_node.o \
             unit/graph/test_rename_node.o \
             unit/graph/test_sample_gate_node.o \
             unit/graph/test_pairwise_math_node.o \
             unit/graph/test_recolor_node.o \
             unit/graph/test_multi_parameter_node.o \
             unit/graph/test_cloud_input_node.o \
             unit/graph/test_cloud_output_node.o \
             unit/graph/test_osc_input_node.o \
             unit/graph/test_osc_output_node.o \
             unit/graph/test_file_reader_node.o \
             unit/graph/test_file_writer_node.o \
             unit/graph/test_ave_color_node.o \
             unit/graph/test_color_wheel_node.o \
             unit/graph/test_loreta_node.o \
             unit/graph/test_volume_control_node.o \
             unit/graph/test_screen_brightness_node.o \
             unit/graph/test_speed_control_node.o \
             unit/graph/test_sun_control_node.o \
             unit/graph/test_fog_control_node.o \
             unit/graph/test_entry_state.o \
             unit/graph/test_exit_state.o \
             unit/graph/test_action_state.o \
             unit/graph/test_timer_state.o \
             unit/graph/test_sync_state.o \
             unit/graph/test_switch_state.o \
             unit/graph/test_state_transition.o \
             unit/graph/test_time_condition.o \
             unit/graph/test_feedback_condition.o \
             unit/graph/test_button_condition.o \
             unit/graph/test_audio_condition.o \
             unit/graph/test_video_condition.o \
             unit/graph/test_classifier.o \
             unit/graph/test_state_machine.o \
             unit/graph/test_actions.o \
             unit/graph/test_action_set.o \
             unit/graph/test_clouds_control_node.o \
             unit/graph/test_rain_control_node.o \
             unit/graph/test_vignette_control_node.o \
             unit/math/test_complex_math.o \
             unit/dsp/test_filter.o \
             unit/dsp/test_spectrum.o \
             unit/dsp/test_window_function.o \
             unit/dsp/test_histogram.o \
             unit/dsp/test_frequency_band.o \
             unit/dsp/test_channel.o \
             unit/dsp/test_multichannel.o \
             unit/dsp/test_resample_processor.o \
             unit/dsp/test_statistics_processor.o \
             unit/dsp/test_hrv_processor.o \
             unit/dsp/test_linear_filter_processor.o \
             unit/dsp/test_fft_processor.o \
             unit/dsp/test_fft.o \
             unit/dsp/test_clock_generator.o \
             unit/dsp/test_channel_reader.o \
             unit/dsp/test_epoch.o \
             unit/dsp/test_filter_generator.o \
             unit/dsp/test_hrv_time_domain.o \
             unit/dsp/test_multi_channel_reader.o \
             unit/dsp/test_spectrum_analyzer_settings.o \
             unit/core/test_vector.o \
             unit/core/test_version.o \
             unit/core/test_aabb.o \
             unit/core/test_fps_counter.o \
             unit/core/test_byte_array.o \
             unit/core/test_memory_file.o \
             unit/core/test_string_character.o \
             unit/dsp/test_channel_base.o \
             unit/core/test_event_source.o \
             unit/core/test_event_handler.o \
             unit/core/test_string_iterator.o \
             unit/core/test_attribute_types.o \
             unit/core/test_attribute_settings.o \
             unit/core/test_attribute_set.o \
             unit/core/test_attribute_text.o \
             unit/core/test_attribute_string_array.o \
             unit/core/test_attribute_factory.o \
             unit/core/test_color_extended.o \
             unit/dsp/test_spectrum_extended.o \
             unit/core/test_math_hyperbolic.o \
             unit/core/test_math_logarithms.o \
             unit/core/test_math_angle_conversion.o \
             unit/core/test_math_interpolation.o \
             unit/dsp/test_window_function_extended.o \
             unit/dsp/test_frequency_band_extended.o \
             unit/dsp/test_filter_extended.o \
             unit/dsp/test_histogram_extended.o \
             unit/math/test_complex_math_extended.o \
             unit/dsp/test_epoch_extended.o \
             unit/core/test_array_extended.o \
             unit/core/test_string_extended.o \
             unit/dsp/test_channel_extended.o \
             unit/dsp/test_fft_extended.o \
             unit/dsp/test_multichannel_extended.o \
             unit/dsp/test_clock_generator_extended.o \
             unit/dsp/test_channel_reader_extended.o \
             unit/dsp/test_resample_processor_extended.o \
             unit/dsp/test_statistics_processor_extended.o \
             unit/dsp/test_statistics_processor_values.o \
             unit/dsp/test_fft_values.o \
             unit/dsp/test_filter_values.o \
             unit/dsp/test_channel_operations.o \
             unit/dsp/test_multi_channel_reader_extended.o \
             unit/dsp/test_fft_processor_extended.o \
             unit/dsp/test_linear_filter_processor_extended.o \
             unit/dsp/test_hrv_processor_extended.o \
             unit/core/test_time_extended.o \
             unit/core/test_vector_extended.o \
             unit/core/test_timer_extended.o \
             unit/core/test_counter_extended.o \
            unit/core/test_aabb_extended.o \
            unit/core/test_byte_array_extended.o \
            unit/core/test_fps_counter_extended.o \
            unit/core/test_version_extended.o \
            unit/core/test_memory_file_extended.o \
            unit/core/test_json_extended.o \
            unit/core/test_string_iterator_extended.o \
            unit/core/test_math_edge_cases.o \
            unit/core/test_array_operations.o \
            unit/core/test_string_operations.o \
            unit/core/test_string_character_extended.o \
            unit/core/test_attributes_extended.o \
            unit/core/test_event_manager_extended.o \
            unit/core/test_log_manager_extended.o \
            unit/core/test_thread_extended.o \
            unit/core/test_mutex_extended.o \
            unit/graph/test_port_extended.o \
            unit/graph/test_connection_extended.o \
            unit/graph/test_math1_node_extended.o \
            unit/graph/test_math2_node_extended.o \
            unit/graph/test_compare_node_extended.o \
            unit/graph/test_logic_node_extended.o \
            unit/graph/test_threshold_node_extended.o \
            unit/graph/test_smooth_node_extended.o \
            unit/graph/test_delay_node_extended.o \
            unit/graph/test_remap_node_extended.o \
            unit/graph/test_freeze_node_extended.o \
            unit/graph/test_switch_node_extended.o \
            unit/graph/test_oscillator_node_extended.o \
            unit/graph/test_signal_generator_node_extended.o \
            unit/graph/test_statistics_node_extended.o \
            unit/graph/test_channel_math_node_extended.o \
            unit/graph/test_fft_node_extended.o \
            unit/graph/test_integral_node_extended.o \
            unit/graph/test_frequency_band_node_extended.o \
            unit/graph/test_linear_filter_node_extended.o \
            unit/graph/test_resample_node_extended.o \
            unit/graph/test_hrv_node_extended.o \
            unit/graph/test_channel_selector_node_extended.o \
            unit/graph/test_channel_selector_node_regression.o \
            unit/graph/test_channel_merger_node_extended.o \
            unit/graph/test_channel_transposer_node_extended.o \
            unit/graph/test_parameter_node_extended.o \
            unit/graph/test_waveform_node_extended.o \
            unit/graph/test_channel_info_node_extended.o \
            unit/graph/test_session_info_node_extended.o \
            unit/graph/test_session_time_node_extended.o \
            unit/graph/test_points_node_extended.o \
            unit/graph/test_annotation_node_extended.o \
            unit/graph/test_meta_info_node_extended.o \
            unit/graph/test_view_node_extended.o \
            unit/graph/test_custom_feedback_node_extended.o \
            unit/graph/test_body_feedback_node_extended.o \
            unit/graph/test_auto_threshold_node_extended.o \
            unit/graph/test_bin_selector_node_extended.o \
            unit/graph/test_biquad_filter_node_extended.o \
            unit/graph/test_dominant_frequency_node_extended.o \
            unit/graph/test_tone_generator_node_extended.o \
            unit/graph/test_rename_node_extended.o \
            unit/graph/test_sample_gate_node_extended.o \
            unit/graph/test_pairwise_math_node_extended.o \
            unit/graph/test_recolor_node_extended.o \
            unit/graph/test_multi_parameter_node_extended.o \
            unit/graph/test_cloud_input_node_extended.o \
            unit/graph/test_cloud_output_node_extended.o \
            unit/graph/test_osc_input_node_extended.o \
            unit/graph/test_osc_output_node_extended.o \
            unit/graph/test_file_reader_node_extended.o \
            unit/graph/test_file_writer_node_extended.o \
            unit/graph/test_ave_color_node_extended.o \
            unit/graph/test_color_wheel_node_extended.o \
            unit/graph/test_loreta_node_extended.o \
            unit/graph/test_volume_control_node_extended.o \
            unit/graph/test_screen_brightness_node_extended.o \
            unit/graph/test_speed_control_node_extended.o \
            unit/graph/test_sun_control_node_extended.o \
            unit/graph/test_fog_control_node_extended.o \
            unit/graph/test_clouds_control_node_extended.o \
            unit/graph/test_rain_control_node_extended.o \
            unit/dsp/test_hrv_extended_values.o \
            unit/dsp/test_spectrum_values.o \
            unit/dsp/test_multichannel_values.o \
            unit/core/test_color_operations.o \
            unit/core/test_json_operations.o \
            unit/dsp/test_channel_buffer.o \
            unit/core/test_time_operations.o \
            unit/core/test_vector_operations.o \
            unit/dsp/test_window_values.o \
            unit/dsp/test_histogram_values.o \
            unit/dsp/test_filter_design.o \
            unit/dsp/test_fft_processing.o \
            unit/core/test_array_sorting.o \
            unit/core/test_string_formatting.o \
            unit/core/test_math_trigonometry.o \
            unit/dsp/test_channel_sync.o \
            unit/dsp/test_spectrum_analysis.o \
            unit/core/test_complex_operations.o \
            unit/core/test_math_power.o \
            unit/core/test_math_clamping.o \
            unit/core/test_math_random.o \
            unit/core/test_math_validation.o \
            unit/core/test_math_fmod.o \
            unit/dsp/test_channel_timing.o \
            unit/dsp/test_multichannel_ops.o \
            unit/core/test_math_log2.o \
            unit/core/test_math_power_of_two.o \
            unit/core/test_swap.o \
            unit/dsp/test_channel_reader_ops.o \
            unit/dsp/test_clock_generator_ops.o \
            unit/core/test_math_abs_ceil_floor.o \
            unit/core/test_math_exp_log.o \
            unit/core/test_math_atan2.o \
            unit/dsp/test_epoch_operations.o \
            unit/dsp/test_filter_generator_ops.o \
            unit/core/test_math_sign.o \
            unit/dsp/test_histogram_operations.o \
            unit/dsp/test_spectrum_statistics.o \
            unit/dsp/test_window_operations.o \
            unit/dsp/test_frequency_band_operations.o \
            unit/core/test_math_misc.o \
            unit/core/test_array_capacity.o \
            unit/core/test_string_search.o \
            unit/core/test_color_components.o \
            unit/dsp/test_fft_basic.o \
            unit/dsp/test_channel_stream.o \
            unit/dsp/test_spectrum_bins.o \
            unit/dsp/test_multichannel_channels.o \
            unit/core/test_math_rounding.o \
            unit/core/test_array_iteration.o \
            unit/core/test_string_manipulation.o \
            unit/core/test_time_arithmetic.o \
            integration/test_eeg_pipeline.o \
            integration/test_filter_chain.o \
            integration/test_multichannel_processing.o \
            integration/test_resampling_pipeline.o \
            integration/test_state_machine_signal.o \
            integration/test_feedback_loop.o \
            integration/test_device_simulation.o \
            integration/test_spectral_analysis.o \
            unit/dsp/test_fft_scaling.o \
            unit/dsp/test_frequency_band_accuracy.o \
            unit/dsp/test_filter_correctness.o \
            integration/test_spectral_pipeline.o \
            unit/dsp/test_audit_dsp_fixes.o \
            unit/dsp/test_audit_node_fixes.o

################################################################################################
# MODE

ifeq ($(MODE),debug)
DEFINES := $(DEFINES)
else
DEFINES := $(DEFINES) -DPRODUCTION_BUILD
endif

################################################################################################
# PLATFORM

ifeq ($(TARGET_OS),osx)
DEFINES   := $(DEFINES) -DNEUROMORE_PLATFORM_OSX
endif

ifeq ($(TARGET_OS),win)
DEFINES   := $(DEFINES) -DNEUROMORE_PLATFORM_WINDOWS
endif

ifeq ($(TARGET_OS),linux)
DEFINES   := $(DEFINES) -DNEUROMORE_PLATFORM_LINUX
endif

################################################################################################
# OBJECTS

OBJS := $(patsubst %,$(OBJDIR)/%,$(OBJS))
CATCH2_OBJ := $(patsubst %,$(OBJDIR)/%,$(CATCH2_OBJ))

# Header dependencies. Unlike Engine/QtBase/Studio, whose objects hang off the
# always-rebuilt `pch` target and are therefore recompiled on every build, the
# test objects are only rebuilt when their own .cpp is newer. Without this a
# change to an engine header left the test objects compiled against the old
# class layouts, and the resulting binary allocated and freed objects at
# different sizes. -MMD writes the depfile alongside the object, -MP adds a
# phony target per header so a deleted or renamed header does not wedge make.
DEPFLAGS   = -MMD -MP
DEPS      := $(OBJS:.o=.d) $(CATCH2_OBJ:.o=.d)

$(OBJDIR)/%.o: $(TESTDIR)/%.cpp
	@$(call mkdir,$(dir $@))
	@echo [CXX] $@
	$(CXX) $(CPUFLAGS) $(DEFINES) $(INCLUDES) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

# Special rule for catch2 amalgamated source
$(OBJDIR)/catch2/catch_amalgamated.o: $(INCDIR)/catch2/catch_amalgamated.cpp
	@$(call mkdir,$(dir $@))
	@echo [CXX] $@
	$(CXX) $(CPUFLAGS) $(DEFINES) $(INCLUDES) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

################################################################################################

build: $(OBJS) $(CATCH2_OBJ)
	@echo [LNK] $(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE)
	@$(call mkdir,$(BINDIR))
	$(CXX) $(CPUFLAGS) $(LINKFLAGS) -o $(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE) $(OBJS) $(CATCH2_OBJ) \
		$(LIBDIR)/Engine-$(BRANDING)$(SUFFIX)$(EXTLIB) \
		$(LIBDIRDEP)/stk$(EXTLIB) \
		$(LIBDIRDEP)/edflib$(EXTLIB) \
		$(LIBDIRDEP)/kissfft$(EXTLIB) \
		$(LIBDIRDEP)/oscpack$(EXTLIB) \
		$(LINKLIBS)

clean:
	-$(call deletefiles,$(OBJDIR),*.o)
	-$(call deletefiles,$(OBJDIR),*.d)
	-$(call deletefiles,$(BINDIR),$(NAME)$(SUFFIX)$(EXTEXE))

run: build
	@echo [RUN] $(NAME)
	@$(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE)

# Run with specific tags (e.g., make run-core, make run-dsp)
run-core: build
	@$(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE) "[core]"

run-dsp: build
	@$(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE) "[dsp]"

run-graph: build
	@$(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE) "[graph]"

run-integration: build
	@$(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE) "[integration]"

run-statemachine: build
	@$(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE) "[statemachine]"

# List all available tests
list: build
	@$(BINDIR)/$(NAME)$(SUFFIX)$(EXTEXE) --list-tests

.DEFAULT_GOAL := build
