
# Currency Converter – Data Driven App

## Project Overview

This project is an interactive currency converter developed using C++ and the openFrameworks library in Visual Studio. The application allows users to convert amounts between British Pounds (GBP) and Euros (EUR) using exchange rate data retrieved from an external API.

The application delivers a simple graphical user interface designed to make currency conversion accessible and easy to use for everyone.

## Features of the app

- Currency conversion between GBP and EUR.
- Exchange rate data retrieved from FreeCurrencyAPI.
- Interactive currency selection buttons.
- Numerical input with decimal support.
- Input validation to prevent invalid characters.
- Backspace functionality to correct input.
- Error messages for unsuccessful API requests.
- Responsive interface that adjusts to the window size.
- Conversion results displayed to two decimal places.
- API key stored outside the source code for security.

## Technologies Used

- C++
- openFrameworks 
- Microsoft Visual Studio
- FreeCurrencyAPI
- GitHub

## Installation and Setup

1. Download and install Microsoft Visual Studio with the Desktop development with C++ workload.
2. Download openFrameworks v0.12.1 for Visual Studio (64-bit).
3. Download this GitHub repository.
4. Place the project folder inside the openFrameworks `apps/myApps` directory.
5. Open `CurrencyConverter.sln` using Visual Studio.
6. Configure the API key using the instructions below.
7. Build and run the application using Ctrl + F5.

## API Key Configuration

The application uses FreeCurrencyAPI to retrieve exchange rate data.

For security reasons, the API key is not included in the source code or GitHub repository.

To configure the API key:

1. Visit https://freecurrencyapi.com/
2. Create an account and obtain an API key.
3. Search for "Edit environment variables for your account" in Windows.
4. Create a new user environment variable.
5. Set the variable name to `FREECURRENCYAPI_KEY`. It has to be with this exact name!
6. Enter your API key as the variable value.
7. Save the changes and restart Visual Studio.

An active internet connection is needed when converting between different currencies otherwise error message will be displayed 

## How to Use the app

1. Launch the application.
2. Enter a numerical amount using the keyboard.
3. Select the source currency using the From button.
4. Select the target currency using the To button.
5. Click Convert or press Enter.
6. View the converted amount in the result panel.

## Input Validation and Error Handling

The application restricts input to numerical characters and a single decimal point. It also checks for missing amounts, missing API keys, unsuccessful API requests, unavailable exchange rates and numerical values that exceed the supported range.

If the source and target currencies are identical, the application uses an exchange rate of 1 without making an API request.

## Project Structure

- `src/main.cpp` – Application entry point.
- `src/ofApp.cpp` – Application logic, graphical interface and user interaction.
- `src/ofApp.h` – Application declarations and variables.
- `CurrencyConverter.sln` – Visual Studio solution.
- `CurrencyConverter.vcxproj` – Visual Studio project configuration.
- `CurrencyConverter.vcxproj.filters` – Project file organisation.
- `icon.rc` – Application resource configuration.

## External Resources

- openFrameworks: https://openframeworks.cc/
- FreeCurrencyAPI: https://freecurrencyapi.com/
- Microsoft Visual Studio: https://visualstudio.microsoft.com/

## AI Acknowledgement

AI was used o assist with debugging

Code Lab 2 – Data Driven App
