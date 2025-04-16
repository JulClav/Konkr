INSTALL_PACKAGES = libsdl2-dev libsdl2-gfx-dev doxygen libsdl2-image-dev

.PHONY: all install doc clean

all: install build

install:
	@echo "Will only work for debian/apt-get using systems"
	rm -rf build konkr_cpp
	@for pkg in $(INSTALL_PACKAGES); do \
	    if ! dpkg -l | grep -q "$$pkg"; then \
	        sudo apt-get install -y $$pkg; \
	    fi; \
	done

build: install
	mkdir build
	cd build && cmake .. && make -j8
	mv build/konkr_cpp konkr_cpp

doc: install build
	rm -rf docs/doxygen
	cd build && cmake --build . --target doc_doxygen
	mv build/docs/html docs/doxygen

	@echo ""
	@echo "The documentation has been generated in 'docs/doxygen/'. Use index.html to view it in your browser."

	HTML_FILE="docs/doxygen/index.html"
	@if command -v xdg-open > /dev/null; then \
	    nohup xdg-open "$$HTML_FILE" > /dev/null 2>&1 & \
	elif command -v open > /dev/null; then \
	    nohup open "$$HTML_FILE" > /dev/null 2>&1 & \
	elif command -v start > /dev/null; then \
	    start "" "$$HTML_FILE" \
	else \
	    echo "No supported open command found"; \
	    exit 1; \
	fi

clean:
	rm -rf build konkr_cpp docs/doxygen


launch:
	./konkr_cpp