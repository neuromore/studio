/*
 * Qt Base
 * Copyright (c) 2012-2016 neuromore Inc.
 * All Rights Reserved.
 */

// include precompiled header
#include <QtBase/Precompiled.h>

// include required headers
#include "ArchiveRequest.h"


using namespace Core;

// constructor
ArchiveRequest::ArchiveRequest(const char* token, const String& itemId, ItemType itemType, Operation operation) : Request()
{
	const bool isFolder = (itemType == ITEMTYPE_FOLDER);
	const bool isArchive = (operation == OPERATION_ARCHIVE);

	// display text
	if (isArchive == true)
		SetDisplayText( isFolder ? "Archiving folder ..." : "Archiving file ..." );
	else
		SetDisplayText( isFolder ? "Restoring folder ..." : "Restoring file ..." );

	// url
	String urlString;
	urlString.Format( "%s/%s/%s", isFolder ? "folders" : "files", itemId.AsChar(), isArchive ? "archive" : "restore" );
	SetUrl( urlString.AsChar() );

	// request method
	SetRequestMethod( REQUESTMETHOD_PUT );

	// url parameters
	AddUrlParameter( "token", token );
}
