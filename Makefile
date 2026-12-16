PROJECT_NAME 	?= toryshark
BUILD_DIR 		:= build
BINARY_DIR 		:= cmake_files
SYSTEMD_DIR  	:= /etc/systemd/system
BIN_DIR      	:= /usr/local/bin
REPO_DIR		:= /var/lib

-include $(BUILD_DIR)/$(BINARY_DIR)/makefile.env

.PHONY: a all configure b build i install u uninstall f find rm clean h help s status

a all: build

configure:
	cmake -B $(BUILD_DIR)/$(BINARY_DIR) -S . -DCMAKE_BUILD_TYPE=Release

b build: configure
	cmake --build $(BUILD_DIR)/$(BINARY_DIR) --parallel

i install: build
	sudo cmake --install $(BUILD_DIR)/$(BINARY_DIR)
	
	sudo chown root:root /usr/local/bin/$(PROJECT_NAME)
	sudo chmod 755 /usr/local/bin/$(PROJECT_NAME)
	
	sudo systemctl daemon-reload
	sudo systemctl enable $(PROJECT_NAME).service
	sudo systemctl restart $(PROJECT_NAME).service
		
	sudo systemctl status $(PROJECT_NAME).service
	sudo journalctl -u $(PROJECT_NAME).service -f

u uninstall:
	-sudo systemctl disable --now $(PROJECT_NAME).service 2>/dev/null || true
	sudo systemctl daemon-reload
	@if [ -f $(BUILD_DIR)/$(BINARY_DIR)/install_manifest.txt ]; then \
		sudo xargs -r rm -f < $(BUILD_DIR)/$(BINARY_DIR)/install_manifest.txt; \
		sudo tac $(BUILD_DIR)/$(BINARY_DIR)/install_manifest.txt \
			| xargs -r dirname \
			| sort -u \
			| while read -r dir; do \
				if [ "$$dir" != "/" ] \
					&& [ "$$dir" != "/usr" ] \
					&& [ "$$dir" != "/usr/local" ] \
					&& [ "$$dir" != "/usr/local/bin" ] \
					&& [ "$$dir" != "/etc" ] \
					&& [ "$$dir" != "/etc/systemd" ] \
					&& [ "$$dir" != "/etc/systemd/system" ]; then \
					sudo rmdir --ignore-fail-on-non-empty "$$dir" 2>/dev/null || true; \
				fi; \
			done; \
	else \
		sudo rm -f $(BIN_DIR)/$(PROJECT_NAME) $(SYSTEMD_DIR)/$(PROJECT_NAME).service; \
	fi
	sudo rm -f $(SYSTEMD_DIR)/$(PROJECT_NAME).service
	sudo systemctl daemon-reload
	-sudo systemctl reset-failed $(PROJECT_NAME).service 2>/dev/null || true

	sudo rm -r  $(REPO_DIR)/$(PROJECT_NAME)
	make rm

f find:
	sudo find /usr/local /etc/systemd "$$HOME/.config/systemd" -name "*$(PROJECT_NAME)*" 2>/dev/null

rm clean:
	rm -rf $(BUILD_DIR)

h help:
	@printf "\nUse: make <target> [PROJECT_NAME=...] [BUILD_DIR=...]\n\n\nAvaliable target's:\n\n  %-20s %s\n  %-20s %s\n  %-20s %s\n  %-20s %s\n  %-20s %s\n  %-20s %s\n\n\n" \
		"h, help" "Show Help Table." \
		"a / b, all / build" "Build Projet." \
		"i, install" "Install Projet." \
		"u, uninstall" "Uninstall Projet." \
		"f, find" "Find Installed Files." \
		"c, clean" "Delete $(BUILD_DIR) File."
		
s status:
	systemctl is-active $(PROJECT_NAME).service
	sudo systemctl status $(PROJECT_NAME).service
	sudo journalctl -u $(PROJECT_NAME).service -f

t test:
	./$(BUILD_DIR)/$(PROJECT_NAME).$(PROJECT_VERSION)/$(PROJECT_NAME) --help
	./$(BUILD_DIR)/$(PROJECT_NAME).$(PROJECT_VERSION)/$(PROJECT_NAME)