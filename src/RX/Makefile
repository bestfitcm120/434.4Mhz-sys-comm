# Convenience wrapper: build / flash the RX firmware from inside src/RX.
# All real build logic lives in the root makefile.

ROOT := ../..

.PHONY: all clean flash size
all:
	$(MAKE) -C $(ROOT) rx

clean:
	$(MAKE) -C $(ROOT) clean-rx

flash:
	$(MAKE) -C $(ROOT) flash-rx

size:
	$(MAKE) -C $(ROOT) size
