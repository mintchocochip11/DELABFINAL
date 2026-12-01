//soft pot
int ribbonSensor = A17;
//major button
int majorButton = 31;
int majorButtonState = LOW;
int lastMajorButtonState = LOW;
//minor button
int minorButton = 30;
int minorButtonState = LOW;
int lastMinorButtonState = LOW;
//diminished button
int dimButton = 29;
int dimButtonState = LOW;
int lastDimButtonState = LOW;
//augmented button
int augButton = 28;
int augButtonState = LOW;
int lastAugButtonState = LOW;
//major seventh button
int majorSeventhButton = 27;
int majorSeventhButtonState = LOW;
//minor seventh button
int minorSeventhButton = 26;
int minorSeventhButtonState = LOW;
//add nine button
int addNineButton = 25;
int addNineButtonState = LOW;
//add elevnth button
int addEleventhButton = 24;
int addEleventhButtonState = LOW;

//for the average code to work
const int numReadings = 10;
int readings[numReadings];
int ind = 0;
int total = 0;
int average = 0;

//for millis
unsigned long theTime = 0;
unsigned long noteLength = 0;

//to save the note that was played
int notePlayed = 60;


void setup() {
  //for buttons to work
  pinMode(minorButton, INPUT);
  pinMode(majorButton, INPUT);
  pinMode(dimButton, INPUT);
  pinMode(augButton, INPUT);
  pinMode(majorSeventhButton, INPUT);
  pinMode(minorSeventhButton, INPUT);
  pinMode(addNineButton, INPUT);
  pinMode(addEleventhButton, INPUT);
  Serial.begin(9600);
  //for millis
  theTime = millis();
  //for the average code to work
  for (int thisReading = 0; thisReading < numReadings; thisReading++) {
    readings[thisReading] = 0;
  }
}

void averagecode() {

  //subtract the last reading:
  total = total - readings[ind];
  //read from the sensor:
  readings[ind] = map(analogRead(ribbonSensor), 0, 1023, 60, 90);
  //add the reading to the total:
  total = total + readings[ind];
  //advance to the next position in the array:
  ind = ind + 1;
  //if we're at the end of the array...
  if (ind >= numReadings)
    //wrap around to the beginning:
    ind = 0;
  //calculate average
  average = total / numReadings;
  //send it to the computer as ASCII digits
}

void addnotes(int = notePlayed) {
  //reading from the button
  majorSeventhButtonState = digitalRead(majorSeventhButton);
  minorSeventhButtonState = digitalRead(minorSeventhButton);
  addNineButtonState = digitalRead(addNineButton);
  addEleventhButtonState = digitalRead(addEleventhButton);
  //if any of the add notes buttons are on, it sends a note to the daw
  if (majorSeventhButtonState == HIGH) {
    usbMIDI.sendNoteOn(notePlayed + 11, 127, 1);
  }
  if (minorSeventhButtonState == HIGH) {
    usbMIDI.sendNoteOn(notePlayed + 10, 127, 1);
  }
  if (addNineButtonState == HIGH) {
    usbMIDI.sendNoteOn(notePlayed + 14, 127, 1);
  }
  if (addEleventhButtonState == HIGH) {
    usbMIDI.sendNoteOn(notePlayed + 17, 127, 1);
  }
}

void offAddNotes(int = notePlayed) {
  //sendsthe added notes off to the daw
  usbMIDI.sendNoteOff(notePlayed + 11, 0, 1);
  usbMIDI.sendNoteOff(notePlayed + 10, 0, 1);
  usbMIDI.sendNoteOff(notePlayed + 14, 0, 1);
  usbMIDI.sendNoteOff(notePlayed + 17, 0, 1);
}

void chordButtons() {
  averagecode();  //grabs the average from the softpot
  usbMIDI.sendNoteOff(average, 0, 1);
  majorButtonState = digitalRead(majorButton);
  minorButtonState = digitalRead(minorButton);
  dimButtonState = digitalRead(dimButton);
  augButtonState = digitalRead(augButton);

  //PLAY MAJOR CHORD
  if (majorButtonState == HIGH) {
    if (lastMajorButtonState == LOW) {
      //PLAY
      theTime = millis();
      notePlayed = average;
      Serial.println(average);
      usbMIDI.sendNoteOn(notePlayed, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 4, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 7, 127, 1);
      addnotes(notePlayed);  //plays the added notes if button pressed
    }
  }
  if (majorButtonState == LOW) {
    if (lastMajorButtonState == HIGH) {
      //STOPS PLAYING
      noteLength = millis() - theTime;
      Serial.println(average);
      usbMIDI.sendNoteOff(notePlayed, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 4, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 7, 0, 1);
      offAddNotes(notePlayed);  //stops the added notes if button pressed
    }
  }
  lastMajorButtonState = majorButtonState;


  //PLAY MINOR CHORD
  if (minorButtonState == HIGH) {
    if (lastMinorButtonState == LOW) {
      //PLAY
      theTime = millis();
      notePlayed = average;
      Serial.println(average);
      usbMIDI.sendNoteOn(notePlayed, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 3, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 7, 127, 1);
      addnotes(notePlayed);  //plays the added notes if button pressed
    }
  }
  if (minorButtonState == LOW) {
    if (lastMinorButtonState == HIGH) {
      //STOPS PLAYING
      noteLength = millis() - theTime;
      Serial.println(average);
      usbMIDI.sendNoteOff(notePlayed, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 3, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 7, 0, 1);
      offAddNotes(notePlayed);  //stops the added notes if button pressed
    }
  }
  lastMinorButtonState = minorButtonState;


  //PLAY DIMINISHED CHORD
  if (dimButtonState == HIGH) {
    if (lastDimButtonState == LOW) {
      //PLAY
      theTime = millis();
      notePlayed = average;
      Serial.println(average);
      usbMIDI.sendNoteOn(notePlayed, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 3, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 6, 127, 1);
      addnotes(notePlayed);  //plays the added notes if button pressed
    }
  }
  if (dimButtonState == LOW) {
    if (lastDimButtonState == HIGH) {
      //STOP PLAYING
      noteLength = millis() - theTime;
      Serial.println(average);
      usbMIDI.sendNoteOff(notePlayed, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 3, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 6, 0, 1);
      offAddNotes(notePlayed);  //stops the added notes if button pressed
    }
  }
  lastDimButtonState = dimButtonState;


  //PLAY AUGMENTED CHORD
  if (augButtonState == HIGH) {
    if (lastAugButtonState == LOW) {
      //PLAY
      theTime = millis();
      notePlayed = average;
      Serial.println(average);
      usbMIDI.sendNoteOn(notePlayed, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 4, 127, 1);
      usbMIDI.sendNoteOn(notePlayed + 8, 127, 1);
      addnotes(notePlayed);  //plays the added notes if button pressed
    }
  }
  if (augButtonState == LOW) {
    if (lastAugButtonState == HIGH) {
      //STOP PLAYING
      noteLength = millis() - theTime;
      Serial.println(average);
      usbMIDI.sendNoteOff(notePlayed, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 4, 0, 1);
      usbMIDI.sendNoteOff(notePlayed + 8, 0, 1);
      offAddNotes(notePlayed);  //stops the added notes if button pressed
    }
  }
  lastAugButtonState = augButtonState;
}

void loop() {

  chordButtons();
}