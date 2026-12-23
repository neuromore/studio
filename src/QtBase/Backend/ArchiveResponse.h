/*
 * Qt Base
 * Copyright (c) 2012-2016 neuromore Inc.
 * All Rights Reserved.
 */

#ifndef __NEUROMORE_ARCHIVERESPONSE
#define __NEUROMORE_ARCHIVERESPONSE

// include required headers
#include "Response.h"


// response for the archive and restore endpoints
// note: a count of zero is a success (the item was already in the requested state), not an error
class QTBASE_API ArchiveResponse : public Response
{
	public:
		// constructor
		ArchiveResponse(QNetworkReply* reply);

		// number of items that actually changed state (archivedCount or restoredCount)
		uint32 GetNumChangedItems() const					{ return mNumChangedItems; }

		// batch this operation belongs to, empty for legacy items archived before batch ids existed
		const char* GetArchiveBatchId() const				{ return mArchiveBatchId.AsChar(); }
		const Core::String& GetArchiveBatchIdString() const	{ return mArchiveBatchId; }

	private:
		uint32			mNumChangedItems;
		Core::String	mArchiveBatchId;
};


#endif
