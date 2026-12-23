# File Operations on Host OS

# Delete Files in Folder by Pattern
# Recursive, and files only: the object trees are nested, and the build expects
# the directory structure (and build/make/obj/.gitkeep) to survive a clean.
# Mirrors the Unix implementations, which use
# `find $(1) -type f -name '$(2)' -delete`.
define deletefiles
	powershell "Get-ChildItem -Path $(1) -Filter $(2) -Recurse -File -ErrorAction SilentlyContinue | Remove-Item -Force"
endef

# Copy Files between Folders by Pattern
define copyfiles
	powershell "Copy-Item $(1) -Destination $(2) -Force"
endef

# Copy Files recursively
define copyfilesrecursive
	powershell "Copy-Item $(1) -Destination $(2) -Force -Recurse"
endef

# Recursively remove folder
define rmdir
	powershell "Remove-Item $(1) -Force -Recurse"
endef

# Create folder and all sub folders
define mkdir
	powershell "New-Item $(1) -ItemType Directory -Force"
endef

# Replace string occurrences in file
define replace
	powershell -Command "(gc $(subst /,\,$(1))) -replace '$(subst /,\,$(2))', '$(subst /,\,$(3))' | Out-File -encoding UTF8 $(subst /,\,$(4))"
endef

# Create APPX unencrypted
define makepkg
	MakeAppx.exe build /o /h SHA256 /f $(subst /,\,$(1)) /op $(subst /,\,$(2))
endef

# Create APPXBUNDLE
define makebundle
	MakeAppx.exe bundle /o /d $(subst /,\,$(1)) /p $(subst /,\,$(2))
endef

# Sign File with pfx without password
define sign
	SignTool.exe sign /a /fd SHA256 /td SHA256 /tr http://timestamp.digicert.com /f $(subst /,\,$(2)) $(subst /,\,$(1))
endef

# Sign File with pfx with password
define signp
	SignTool.exe sign /a /fd SHA256 /td SHA256 /tr http://timestamp.digicert.com /f $(subst /,\,$(2)) /p $(3) $(subst /,\,$(1))
endef

# Create .pri resources
define makepri
	MakePri.exe new /v /o /cf $(subst /,\,$(1)) /pr $(subst /,\,$(2)) /of $(subst /,\,$(3)) /IndexName $(4)
endef

# Create ZIP
define makezip
	powershell Compress-Archive -Force $(1) $(2)
endef

# Move Folder or File
define move
	powershell Move-Item -Force -Path $(1) -Destination $(2)
endef

# Sleep n seconds
define sleep
	powershell Start-Sleep -Seconds $(1)
endef
