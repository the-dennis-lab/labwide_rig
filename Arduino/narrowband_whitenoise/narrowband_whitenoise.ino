#include <Audio.h>
#include <Wire.h>
#include <SPI.h>

// --- Synthesis Objects ---
AudioSynthNoiseWhite     noiseGen;
AudioFilterBiquad        filterBP;
AudioAmplifier           amp;
AudioEffectEnvelope      envelope;

// --- Output System ---
AudioOutputI2S           audioOutput;
AudioControlSGTL5000     sgtl5000_1;

// --- Audio Connections (Patch Cords) ---
AudioConnection          patchCord1(noiseGen, 0, filterBP, 0);
AudioConnection          patchCord2(filterBP, 0, amp, 0); 
AudioConnection          patchCord3(amp, 0, envelope, 0);
AudioConnection          patchCord4(envelope, 0, audioOutput, 0);
AudioConnection          patchCord5(envelope, 0, audioOutput, 1);

String command;

void setup() {
  Serial.begin(9600);
  
  // Audio connections require memory to work
  AudioMemory(12); 
  
  sgtl5000_1.enable();
 

  // Initialize Synthesis Parameters
  noiseGen.amplitude(1);
  
  amp.gain(2.8); //This gain only matches the maximum sound intensity (dbA) to the cricket noise if the center frequency is 12kHz
  
}

void loop() {
  // Parse incoming Serial commands (ex. 2_0.8_8000_200)
  if (Serial.available()) {
    Serial.setTimeout(50);
    command = Serial.readStringUntil('_');
    float vol = Serial.parseFloat();
    float centerfrequency = Serial.parseFloat();
    int dur = Serial.parseInt();
    // Dynamically adjust audio board volume via serial string
    sgtl5000_1.volume(vol);

    // Trigger the custom generated bandpass noise burst
    if (command.equals("128")) {      
      // Set filter
      filterBP.setBandpass(0, centerfrequency, 3.333);
      filterBP.setBandpass(1, centerfrequency, 3.333);

      // THEN trigger envelope
      envelope.attack(10);
      envelope.hold(0);
      envelope.decay(0);
      envelope.sustain(1.0);
      envelope.release(10);

      // Prints information on centerfrequency and duration of stimuli
      Serial.printf("Triggering noise burst at %.1f Hz %d ms\n", centerfrequency, dur);

      // Play sound for set duration
      envelope.noteOn();
      delay(dur);
      envelope.noteOff();
    }
  }
}  
