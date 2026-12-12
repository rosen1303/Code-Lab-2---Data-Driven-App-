#include "ofApp.h"
#include <cmath>
#include <cstdlib>
#include <stdexcept>

//--------------------------------------------------------------
void ofApp::setup() {
	// This Sets the application window title.
	ofSetWindowTitle("Currency Converter");

	// Load different font sizes for the heading, instructions and values.
	headingFont.load(OF_TTF_SANS, 40);
	bodyFont.load(OF_TTF_SANS, 16);
	valueFont.load(OF_TTF_SANS, 24);
}

//--------------------------------------------------------------
void ofApp::update() {
}

//--------------------------------------------------------------
void ofApp::draw() {
	// Set the background colour of the whole  application.
	ofBackground(13, 22, 36);

	// Calculate the layout based on the current window size.
	// This allows the interface to adjust when the window is resized on small screen or full screen on dekstop.
	const float width = ofGetWidth();
	const float height = ofGetHeight();
	const float left = width * 0.06f;
	const float top = height * 0.07f;
	const float panelWidth = width * 0.88f;
	const float panelHeight = height * 0.86f;
	const float centerX = width * 0.5f;

	// Helper function to centre text and scale it down when necessary.
	// This prevents longer text from extending outside the text box.
	auto drawCentered = [](ofTrueTypeFont & font,
							const std::string & text,
							float x, float y, float maxWidth) {
		const ofRectangle bounds = font.getStringBoundingBox(text, 0, 0);

		const float scale = bounds.width > maxWidth ? maxWidth / bounds.width : 1.0f;

		ofPushMatrix();
		ofTranslate(x, y);
		ofScale(scale, scale, 1.0f);

		font.drawString(text,
			-bounds.x - bounds.width * 0.5f,
			-bounds.y - bounds.height * 0.5f);

		ofPopMatrix();
	};

	// Draw the main background panel.
	ofSetColor(25, 39, 58);
	ofDrawRectRounded(left, top, panelWidth, panelHeight, 22);

	// Display the application heading.
	ofSetColor(245, 248, 252);
	drawCentered(headingFont, "Currency Converter", centerX,
		top + panelHeight * 0.15f, panelWidth * 0.9f);

	// Display instructions explaining how to use the programme.
	ofSetColor(176, 194, 215);
	drawCentered(bodyFont,
		"Type an amount, choose your currencies, then click Convert.",
		centerX, top + panelHeight * 0.25f, panelWidth * 0.9f);

	// Calculate the position and size of the amount.
	const float fieldLeft = left + panelWidth * 0.12f;
	const float fieldWidth = panelWidth * 0.76f;
	const float amountY = top + panelHeight * 0.35f;
	const float amountHeight = panelHeight * 0.12f;

	// Draw the amount input field.
	ofSetColor(13, 24, 39);
	ofDrawRectRounded(fieldLeft, amountY,
		fieldWidth, amountHeight, 12);

	// Display the amount entered by the user.
	ofSetColor(245, 248, 252);
	drawCentered(valueFont, "Amount: " + amountText, centerX,
		amountY + amountHeight * 0.5f, fieldWidth * 0.9f);

	// Calculate the layout of the two currency selection buttons.
	const float gap = fieldWidth * 0.04f;
	const float buttonWidth = (fieldWidth - gap) * 0.5f;
	const float buttonY = top + panelHeight * 0.52f;
	const float buttonHeight = panelHeight * 0.11f;

	// Store the button boundaries for mouse interaction.
	fromButton.set(fieldLeft, buttonY, buttonWidth, buttonHeight);
	toButton.set(fieldLeft + buttonWidth + gap,
		buttonY, buttonWidth, buttonHeight);

	// Draw the currency selection buttons.
	ofSetColor(42, 76, 112);
	ofDrawRectRounded(fromButton.x, fromButton.y,
		buttonWidth, buttonHeight, 12);
	ofDrawRectRounded(toButton.x, toButton.y,
		buttonWidth, buttonHeight, 12);

	// Display the currently selected source and target currencies.
	ofSetColor(245, 248, 252);
	drawCentered(bodyFont, "From: " + fromCurrency,
		fromButton.x + buttonWidth * 0.5f,
		buttonY + buttonHeight * 0.5f, buttonWidth * 0.9f);

	drawCentered(bodyFont, "To: " + toCurrency,
		toButton.x + buttonWidth * 0.5f,
		buttonY + buttonHeight * 0.5f, buttonWidth * 0.9f);

	// Calculate the position and size of the Convert button.
	const float convertY = top + panelHeight * 0.66f;
	const float convertHeight = panelHeight * 0.09f;
	convertButton.set(fieldLeft, convertY,
		fieldWidth, convertHeight);

	// Draw the Convert button.
	ofSetColor(145, 233, 208);
	ofDrawRectRounded(fieldLeft, convertY,
		fieldWidth, convertHeight, 12);

	ofSetColor(13, 24, 39);
	drawCentered(bodyFont, "Convert", centerX,
		convertY + convertHeight * 0.5f, fieldWidth * 0.9f);

	// Calculate the position and size of the result panel.
	const float resultY = top + panelHeight * 0.79f;
	const float resultHeight = panelHeight * 0.15f;

	ofSetColor(20, 54, 57);
	ofDrawRectRounded(fieldLeft, resultY,
		fieldWidth, resultHeight, 14);

	// Display the conversion result, error message.
	ofSetColor(145, 233, 208);
	drawCentered(valueFont,
		resultText.empty() ? "Result appears here" : resultText,
		centerX, resultY + resultHeight * 0.5f, fieldWidth * 0.9f);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {

	// Start the currency conversion when Enter is pressed eitehr by mouse or keyboard.
	if (key == OF_KEY_RETURN) {

		// Prevent conversion if the user has not entered a valid amount.
		if (amountText.empty() || amountText == ".") {
			resultText = "Enter an amount first.";
			return;
		}

		try {
			// Convert the user's text input into a numerical value.
			const double amount = std::stod(amountText);
			double rate = 1.0;

			// An API request is only needed when the currencies differ.
			// Identical currencies use an exchange rate of 1.
			if (fromCurrency != toCurrency) {

				// Retrieve the API key from a Windows environment variable.
				// This prevents the private key from being stored in the code.
				const char * apiKey = std::getenv("FREECURRENCYAPI_KEY");

				// Check whether the API key is available.
				if (apiKey == nullptr || *apiKey == '\0') {
					resultText = "API key missing. Check your Windows user variables.";
					return;
				}

				// Construct the API URL using the selected currencies GBP and EUR.
				const std::string url = "https://api.freecurrencyapi.com/v1/latest?base_currency="
					+ fromCurrency + "&currencies=" + toCurrency;

				// Create an HTTP request and include the API key.
				ofHttpRequest request(url, "exchangeRate");
				request.headers["apikey"] = apiKey;

				// Limit the request timeout to five seconds.
				request.timeoutSeconds = 5;

				// Send the request and retrieve the API response.
				ofURLFileLoader loader;
				const ofHttpResponse response = loader.handleRequest(request);

				// Handle unsuccessful requests, including connection problems such as loss of WiFi.
				if (response.status != 200) {
					resultText = "Could not fetch the rate. Check your connection or API key.";
					return;
				}

				// Parse the JSON response returned by the API.
				const ofJson json = ofJson::parse(response.data.getText(), nullptr, false);

				// Check that the response contains a valid exchange rate.
				if (!json.contains("data")
					|| !json["data"].contains(toCurrency)
					|| !json["data"][toCurrency].is_number()) {

					resultText = "The API returned no rate for that currency.";
					return;
				}

				// Extract the exchange rate for the selected target currency.
				rate = json["data"][toCurrency].get<double>();
			}

			// Calculate the converted amount using the exchange rate.
			const double convertedAmount = amount * rate;

			// Prevent invalid or excessively large results.
			if (!std::isfinite(convertedAmount)) {
				resultText = "That amount is too large.";
				return;
			}

			// Format the conversion result to two decimal places.
			resultText = amountText + " " + fromCurrency + " = "
				+ ofToString(convertedAmount, 2) + " " + toCurrency;

		} catch (const std::out_of_range &) {

			// Handle amounts that exceed the supported numerical range.
			resultText = "That amount is too large.";
		}

		return;
	}

	// Allow the user to remove the last character using Backspace.
	if (key == OF_KEY_BACKSPACE && !amountText.empty()) {
		amountText.pop_back();

		// Only accept numerical characters between 0 and 9.
	} else if (key >= '0' && key <= '9') {
		amountText += static_cast<char>(key);

		// Allow only one decimal point to prevent invalid numerical input.
	} else if (key == '.' && amountText.find('.') == std::string::npos) {
		amountText += '.';
	}
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key) {
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y) {
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

	// Run the same conversion process when the Convert button is clicked.
	if (convertButton.inside(x, y)) {
		keyPressed(OF_KEY_RETURN);
		return;
	}

	// Switch the source currency between GBP and EUR.
	if (fromButton.inside(x, y)) {
		fromCurrency = (fromCurrency == "GBP") ? "EUR" : "GBP";
		resultText.clear();

		// Switch the target currency between GBP and EUR.
	} else if (toButton.inside(x, y)) {
		toCurrency = (toCurrency == "GBP") ? "EUR" : "GBP";
		resultText.clear();
	}
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {
}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y) {
}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y) {
}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {
}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) {
}

