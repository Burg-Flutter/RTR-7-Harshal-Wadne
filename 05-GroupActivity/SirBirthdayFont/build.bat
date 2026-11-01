cl.exe /c /EHsc OGL.c font.c

rc.exe OGL.rc

link.exe OGL.obj font.obj OGL.res user32.lib gdi32.lib /SUBSYSTEM:WINDOWS

