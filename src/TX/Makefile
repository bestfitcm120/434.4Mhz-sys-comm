# Convenience wrapper: build / flash the TX firmware from inside src/TX.
# All real build logic lives in the root makefile.

ROOT := ../..

.PHONY: all clean flash size
all:
	$(MAKE) -C $(ROOT) tx

clean:
	$(MAKE) -C $(ROOT) clean-tx

flash:
	$(MAKE) -C $(ROOT) flash-tx

size:
	$(MAKE) -C $(ROOT) size
