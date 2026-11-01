cl.exe /c OGL.c Aashram.c Road.c tree.c scene2.c scene1.c pond.c flowers.c tent.c car.c sagar_objects.c person_srinivas.c hemant_person.c birthday_boy.c street_light.c

rc.exe OGL.rc

link.exe OGL.obj Aashram.obj Road.obj tree.obj scene2.obj scene1.obj pond.obj flowers.obj tent.obj car.obj sagar_objects.obj person_srinivas.obj hemant_person.obj birthday_boy.obj street_light.obj OGL.res user32.lib gdi32.lib opengl32.lib glu32.lib /SUBSYSTEM:WINDOWS