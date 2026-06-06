
SUBDIRS := Ex_1_and_2_Graph_and_Euler_Circuit  Ex_3  Ex_4  Ex_5  Ex_6  Ex_7

.PHONY: all clean $(SUBDIRS)

all: $(SUBDIRS)

$(SUBDIRS):
	$(MAKE) -C $@

clean:
	for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir clean; \
	done
