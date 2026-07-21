#include <LiquidCrystal.h>
#include <Keypad.h>

LiquidCrystal lcd(12,11,A3,A2,A1,A0);

#define cardBtn 13
#define buzzer 10
#define blueLED A4
#define greenLED A5
#define redLED 1  
const byte ROWS=4, COLS=4;
char keys[ROWS][COLS]={
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS]={9,8,7,6};
byte colPins[COLS]={5,4,3,2};
Keypad keypad=Keypad(makeKeymap(keys),rowPins,colPins,ROWS,COLS);

String pin="1234";
String input="";
long balance=1000;

bool cardInserted=false;
int mode=0;
int attempts=0;
bool cardBlocked=false;

long withdrawLimit=10000;
long withdrawnToday=0;

unsigned long lastActivityTime=0;
unsigned long timeout=15000;

String history[20];
int historyCount=0;
int stmtIndex=0;

void ledOff(){
  digitalWrite(blueLED,LOW);
  digitalWrite(greenLED,LOW);
  digitalWrite(redLED,LOW);
}
void ledBlue(){
  digitalWrite(redLED,LOW);
  digitalWrite(greenLED,LOW);
  digitalWrite(blueLED,HIGH);
}
void ledGreen(){
  digitalWrite(blueLED,LOW);
  digitalWrite(redLED,LOW);
  digitalWrite(greenLED,HIGH);
}
void ledRed(){
  digitalWrite(blueLED,LOW);
  digitalWrite(greenLED,LOW);
  digitalWrite(redLED,HIGH);
}

void keyBeep(){
  tone(buzzer,1000,30); // 30ms = just a click
}
void successBeep(){
  ledGreen();
  tone(buzzer,1000,100);
  delay(150);
  tone(buzzer,1500,150);
  delay(600);
  ledBlue();
}
void errorBeep(){
  ledRed();
  tone(buzzer,300,300);
  delay(500);
  ledBlue();
}
void doneBeep(){
  ledGreen();
  tone(buzzer,1200,100);
  delay(150);
  tone(buzzer,1500,150);
  delay(600);
  ledBlue();
}

void addHistory(String txt){
  if(historyCount<20){
    history[historyCount++]=txt;
  }
}

//  After card is removed, always go to "Insert Card" screen, never timeout on idle
void goToInsertCard(){
  cardInserted=false;
  input="";
  attempts=0;
  mode=0;
  ledBlue();
  lcd.clear();
  lcd.print("Insert Card");
}

// Full reset when starting fresh session
void resetSession(){
  balance=1000;
  withdrawnToday=0;
  historyCount=0;
  input="";
  attempts=0;
  mode=0;
}

void showMenu(){
  lcd.clear();
  lcd.print("1Bal 2With 3Dep");
  lcd.setCursor(0,1);
  lcd.print("4Stmt 5PIN");
  mode=2;
}

//  "Remove Card OR Press A to go back" logic
void waitRemoveCardOrBack(){
  // Wait for either card removal (button press) or 'A' key to go back
  while(true){
    if(digitalRead(cardBtn)==LOW){
      // Card removed
      delay(50); // debounce
      doneBeep();
      goToInsertCard();
      return;
    }
    char k=keypad.getKey();
    if(k=='A'){
      // Go back to main menu without removing card
      lastActivityTime=millis();
      showMenu();
      return;
    }
  }
}

// For blocked card - only option is to remove card, no going back
void waitRemoveCardBlocked(){
  while(digitalRead(cardBtn)==HIGH); // wait for button press
  delay(50);
  cardBlocked=false;
  cardInserted=false;
  resetSession();
  // Wait for button to be RELEASED         
  while(digitalRead(cardBtn)==LOW);          
  delay(100);                                
  // Show Insert Card screen
  ledBlue();
  lcd.clear();
  lcd.print("Insert Card");
}

void setup(){
  pinMode(cardBtn,INPUT_PULLUP);
  pinMode(buzzer,OUTPUT);
  pinMode(blueLED,OUTPUT);
  pinMode(greenLED,OUTPUT);
  pinMode(redLED,OUTPUT);
  ledOff();
  lcd.begin(16,2);

  // Show Welcome screen on startup for 2 seconds with done beep
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Welcome to the");
  lcd.setCursor(0,1);
  lcd.print("    ATM!    ");
  doneBeep();
  delay(2000);

  goToInsertCard();
}

void loop(){

  // Timeout check ONLY when card is inserted
  if(cardInserted && millis()-lastActivityTime>timeout && mode!=1){
    lcd.clear();
    lcd.print("Session Timeout");
    lcd.setCursor(0,1);
    lcd.print("Rm card or A=bk");
    errorBeep();
    waitRemoveCardOrBack();
    return;
  }

  // Card not inserted - just wait for card, no timeout logic here
  if(!cardInserted){
    if(digitalRead(cardBtn)==LOW){
      delay(50); // debounce
      cardInserted=true;
      resetSession();
      lcd.clear();
      lcd.print("Processing...");
      delay(2000);
      lcd.clear();
      lcd.print("Enter PIN:");
      mode=1;
      lastActivityTime=millis();
    }
    return;
  }

  char key=keypad.getKey();
  if(!key) return;

  keyBeep();
  lastActivityTime=millis();

  // D key = logout (except in PIN entry mode)
  if(key=='D' && mode!=1){
    // Step 1: Show "Remove Card" only - no back option
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Please Remove");
    lcd.setCursor(0,1);
    lcd.print("Your Card");
    while(digitalRead(cardBtn)==HIGH); // wait until button pressed
    delay(50); // debounce
    cardInserted=false;
    // Step 2: Thank You + Visit Again for 2 seconds with done beep
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("  Thank You!  ");
    lcd.setCursor(0,1);
    lcd.print(" Visit Again! ");
    doneBeep();
    delay(2000);
    // Step 3: Welcome to the ATM for 2 seconds with done beep
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Welcome to the");
    lcd.setCursor(0,1);
    lcd.print("    ATM!    ");
    doneBeep();
    delay(2000);
    // Step 4: Insert Card screen
    resetSession();
    goToInsertCard();
    return;
  }

  // B key = backspace (except in PIN mode handled separately)
  if(key=='B' && mode!=1 && mode!=8 && mode!=9 && input.length()>0){
    input.remove(input.length()-1);
    lcd.setCursor(0,1);
    lcd.print("                ");
    lcd.setCursor(0,1);
    lcd.print(input);
    return;
  }

  // A key = back to menu (except PIN mode and statement browse)
  if(key=='A' && mode!=1 && mode!=8 && mode!=9){
    showMenu();
    return;
  }

  // ---- PIN ENTRY (mode 1) ----
  if(mode==1){
  
    if(cardBlocked){
      lcd.clear();
      lcd.print("Card Blocked");    
      lcd.setCursor(0,1);
      lcd.print("Remove Card");      
      errorBeep();
      waitRemoveCardBlocked();
      return;
    }

    if(key=='#'){
      if(input==pin){
        lcd.clear();
        lcd.print("Welcome!");
        successBeep();
        showMenu();
      } else {
        attempts++;
        lcd.clear();
        lcd.print("Incorrect PIN");
        errorBeep();
        delay(500);

        if(attempts>=3){
          cardBlocked=true;
          lcd.clear();
          lcd.print("Card Blocked");
          lcd.setCursor(0,1);
          lcd.print("Remove Card");
          waitRemoveCardBlocked();
        } else {
          lcd.clear();
          lcd.print("Enter PIN:");
        }
      }
      input="";
    }
    else if(key=='B'){
      // backspace in PIN
      if(input.length()>0){
        input.remove(input.length()-1);
        lcd.setCursor(0,1);
        lcd.print("                ");
        lcd.setCursor(0,1);
        for(int i=0;i<(int)input.length();i++) lcd.print("*");
      }
    }
    else{
      input+=key;
      lcd.setCursor(0,1);
      lcd.print("                ");
      lcd.setCursor(0,1);
      for(int i=0;i<(int)input.length();i++) lcd.print("*");
    }
  }

  // ---- MAIN MENU (mode 2) ----
  else if(mode==2){
    if(key=='1'){
      lcd.clear();
      lcd.print("Balance:");
      lcd.setCursor(0,1);
      lcd.print(balance);
      mode=50;
    }
    else if(key=='2'){
      lcd.clear();
      lcd.print("Withdraw Amt:");
      input="";
      mode=3;
    }
    else if(key=='3'){
      lcd.clear();
      lcd.print("Deposit Amt:");
      input="";
      mode=4;
    }
    else if(key=='4'){
      if(historyCount==0){
        lcd.clear();
        lcd.print("No Transactions");
        delay(1500);
        showMenu();
      } else {
        stmtIndex=0;
        lcd.clear();
        lcd.print(history[stmtIndex]);
        mode=6;
      }
    }
    else if(key=='5'){
      lcd.clear();
      lcd.print("Old PIN:");
      input="";
      mode=8;
    }
  }

  // ---- BALANCE SCREEN (mode 50) ----
  else if(mode==50){
    if(key=='A') showMenu();
  }

  // ---- WITHDRAW (mode 3) ----
  else if(mode==3){
    if(key=='#'){
      long money=input.toInt();
      lcd.clear();
      if(money<=0){
        lcd.print("Invalid Amount");
        errorBeep();
        delay(1500);
        showMenu();
      }
      // Check cumulative withdrawn total, allow up to full 10000 across multiple withdrawals
      else if(money>balance){
        lcd.print("Insufficient Bal");
        errorBeep();
        delay(1500);
        showMenu();
      }
      else if(withdrawnToday+money>withdrawLimit){
        lcd.clear();
        lcd.print("Daily Limit");
        lcd.setCursor(0,1);
        lcd.print("Exceeded");
        errorBeep();
        delay(1500);
        showMenu();
      }
      else{
        balance-=money;
        withdrawnToday+=money;
        lcd.print("Take Cash:");
        lcd.setCursor(0,1);
        lcd.print(money);
        addHistory("W:"+String(money));
        successBeep();
        delay(2000);
        showMenu();
      }
      input="";
    }
    else if(key=='B'){
      if(input.length()>0){
        input.remove(input.length()-1);
        lcd.setCursor(0,1);
        lcd.print("                ");
        lcd.setCursor(0,1);
        lcd.print(input);
      }
    }
    else{
      input+=key;
      lcd.setCursor(0,1);
      lcd.print(input);
    }
  }

  // ---- DEPOSIT (mode 4) ----
  else if(mode==4){
    if(key=='#'){
      long money=input.toInt();
      lcd.clear();
      if(money<=0){
        lcd.print("Invalid Amount");
        errorBeep();
        delay(1500);
        showMenu();
      } else {
        balance+=money;
        lcd.print("Deposited:");
        lcd.setCursor(0,1);
        lcd.print(money);
        addHistory("D:"+String(money));
        successBeep();
        delay(2000);
        showMenu();
      }
      input="";
    }
    else if(key=='B'){
      if(input.length()>0){
        input.remove(input.length()-1);
        lcd.setCursor(0,1);
        lcd.print("                ");
        lcd.setCursor(0,1);
        lcd.print(input);
      }
    }
    else{
      input+=key;
      lcd.setCursor(0,1);
      lcd.print(input);
    }
  }

  // ---- STATEMENT (mode 6) ----
  else if(mode==6){
    if(key=='8' && stmtIndex<historyCount-1){
      stmtIndex++;
      lcd.clear();
      lcd.print(history[stmtIndex]);
    }
    if(key=='2' && stmtIndex>0){
      stmtIndex--;
      lcd.clear();
      lcd.print(history[stmtIndex]);
    }
    if(key=='A') showMenu();
  }

  // ---- CHANGE PIN - verify old (mode 8) ----
  else if(mode==8){
    if(key=='#'){
      if(input==pin){
        lcd.clear();
        lcd.print("New PIN:");
        input="";
        mode=9;
      } else {
        lcd.clear();
        lcd.print("Wrong PIN");
        errorBeep();
        delay(1500);
        showMenu();
      }
    }
    else if(key=='B'){
      if(input.length()>0){
        input.remove(input.length()-1);
        lcd.setCursor(0,1);
        lcd.print("                ");
        lcd.setCursor(0,1);
        for(int i=0;i<(int)input.length();i++) lcd.print("*");
      }
    }
    else{
      input+=key;
      lcd.setCursor(0,1);
      lcd.print("                ");
      lcd.setCursor(0,1);
      for(int i=0;i<(int)input.length();i++) lcd.print("*");
    }
  }

  // ---- CHANGE PIN - enter new (mode 9) ----
  else if(mode==9){
    if(key=='#'){
      pin=input;
      lcd.clear();
      lcd.print("PIN Updated!");
      successBeep();
      delay(1500);
      showMenu();
      input="";
    }
    else if(key=='B'){
      if(input.length()>0){
        input.remove(input.length()-1);
        lcd.setCursor(0,1);
        lcd.print("                ");
        lcd.setCursor(0,1);
        for(int i=0;i<(int)input.length();i++) lcd.print("*");
      }
    }
    else{
      input+=key;
      lcd.setCursor(0,1);
      lcd.print("                ");
      lcd.setCursor(0,1);
      for(int i=0;i<(int)input.length();i++) lcd.print("*");
    }
  }

}