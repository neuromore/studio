/*
 * Qt Base
 * Copyright (c) 2012-2016 neuromore Inc.
 * All Rights Reserved.
 */

#ifndef __NEUROMORE_FILEHIERARCHYGETREQUEST
#define __NEUROMORE_FILEHIERARCHYGETREQUEST

// include required headers
#include "Request.h"


class QTBASE_API FileHierarchyGetRequest : public Request
{
	public:
		// set includeArchived to true to also receive archived files and folders,
		// they are left out of the hierarchy otherwise
		FileHierarchyGetRequest(const char* token, const Core::String& userId, bool includeArchived=false);
};


#endif
