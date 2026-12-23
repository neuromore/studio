/*
 * Qt Base
 * Copyright (c) 2012-2016 neuromore Inc.
 * All Rights Reserved.
 */

// include precompiled header
#include <QtBase/Precompiled.h>

// include required headers
#include "ArchiveResponse.h"


using namespace Core;

// constructor
// handleCustomErrorCodes is on: the backend only distinguishes the causes of a refusal
// (locked folder, root folder, missing permission, ...) through meta.message, so the caller
// shows that message itself instead of the generic error dialog
ArchiveResponse::ArchiveResponse(QNetworkReply* reply) : Response(reply, true)
{
	mNumChangedItems = 0;

	// check for errors
	if (mHasError == true)
		return;

	// on errors there is no data item at all, so always guard for its absence
	Json::Item dataItem = mJson.Find("data");
	if (dataItem.IsObject() == false)
		return;

	// archive uses 'archivedCount', restore uses 'restoredCount'
	Json::Item archivedCountItem = dataItem.Find("archivedCount");
	Json::Item restoredCountItem = dataItem.Find("restoredCount");

	if (archivedCountItem.IsInt() == true)
		mNumChangedItems = archivedCountItem.GetInt();
	else if (restoredCountItem.IsInt() == true)
		mNumChangedItems = restoredCountItem.GetInt();

	// batch id (null for legacy data)
	Json::Item batchIdItem = dataItem.Find("archiveBatchId");
	if (batchIdItem.IsString() == true)
		mArchiveBatchId = batchIdItem.GetString();
}
