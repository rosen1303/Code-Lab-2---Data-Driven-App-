#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp{
	public:
		void setup();
		void update();
		void draw();
		
		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y);
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);
		std::string amountText;
		std::string resultText;
		std::string fromCurrency = "GBP";
		std::string toCurrency = "EUR";
		ofRectangle fromButton { 40, 110, 130, 32 };
		ofRectangle toButton { 185, 110, 130, 32 };
		ofRectangle convertButton;
		ofTrueTypeFont headingFont;
		ofTrueTypeFont bodyFont;
		ofTrueTypeFont valueFont;
};
