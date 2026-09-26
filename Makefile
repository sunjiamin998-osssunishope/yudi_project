CC=sdcc
CFLAGS=-mmcs51 --model-small --std-sdcc11 --opt-code-size -Iinclude
BUILD=build

NAMES=delay rain key motor led lcd1602 uart main
RELS=$(addprefix $(BUILD)/,$(addsuffix .rel,$(NAMES)))

all: $(BUILD)/smart_clothes.hex

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.rel: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/smart_clothes.ihx: $(RELS)
	$(CC) -mmcs51 --model-small --out-fmt-ihx $(RELS) -o $@

$(BUILD)/smart_clothes.hex: $(BUILD)/smart_clothes.ihx
	cp $< $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
