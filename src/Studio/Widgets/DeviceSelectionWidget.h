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

#ifndef __NEUROMORE_DEVICESELECTIONWIDGET_H
#define __NEUROMORE_DEVICESELECTIONWIDGET_H

// include required headers
#include "../Config.h"
#include <BciDevice.h>
#include <EngineManager.h>

#include <QComboBox>


class DeviceSelectionWidget : public QComboBox, public Core::EventHandler
{
	Q_OBJECT
	public:
		// constructor & destructor
		DeviceSelectionWidget(QWidget* parent=NULL);
		virtual ~DeviceSelectionWidget();

		// initialize
		void Init();
		void ReInit();

		// enable active-device following mode
		void SetUseActiveDeviceEnabled(bool enable = true);

		Device* GetSelectedDevice() const;

		// EVENTS ---------------------------------------------
		virtual void OnActiveBciChanged(BciDevice* device) override;
		virtual void OnDeviceAdded(Device* device) override;
		virtual void OnRemoveDevice(Device* device) override;
		virtual void OnDeviceRemoved(uint32 deviceId) override;
		// ----------------------------------------------------

	signals:
		void DeviceSelectionChanged(Device* device);
	
	private slots:
		void OnCurrentIndexChanged(int index);

	private:
		void UpdateSelection(Device* activeDevice);
		bool mUseActiveDevice;	// always switch to the active device
};


#endif
