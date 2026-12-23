/*
 * Qt Base
 * Copyright (c) 2012-2016 neuromore Inc.
 * All Rights Reserved.
 */

#ifndef __NEUROMORE_ARCHIVEREQUEST
#define __NEUROMORE_ARCHIVEREQUEST

// include required headers
#include "Request.h"


// archive or restore a file or a folder
// the four backend endpoints share one shape, so one request class covers all of them:
//   PUT /api/files/{fileId}/archive     PUT /api/files/{fileId}/restore
//   PUT /api/folders/{folderId}/archive PUT /api/folders/{folderId}/restore
class QTBASE_API ArchiveRequest : public Request
{
	public:
		enum ItemType
		{
			ITEMTYPE_FILE,
			ITEMTYPE_FOLDER
		};

		enum Operation
		{
			OPERATION_ARCHIVE,
			OPERATION_RESTORE
		};

		ArchiveRequest(const char* token, const Core::String& itemId, ItemType itemType, Operation operation);
};


#endif
