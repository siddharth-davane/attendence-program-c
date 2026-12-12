#include<stdio.h>
#if defined(_WIN32)
#include<windows.h>//required to switch to utf8 output mode
#endif

int detectUnassignedRollNumbers(short int presenty[], int checkUpto);

void outputList(FILE* outfile, short int presenty[], int outUpto);
void outputTablePresent(FILE* outfile, short int presenty[], int outUpto);
void outputTableAbsent(FILE* outfile, short int presenty[], int outUpto);
void outputTableUnassigned(FILE* outfile, short int presenty[], int outUpto);


int main(){
	
#if defined(_WIN32)
	SetConsoleOutputCP(65001);//needs windows.h
#endif


  printf("Attendance Counter V1.2.2\ncontrols:\ny: Present\nn: Absent\n");
  printf("j/J: jump to roll.no\n!: Finish\n Max students: 100");

  short int presenty[100] ={0};// fill array with 0, removes old unknown values in the memory
  const int MAX_PRESENTY= 99;
  int jump_no, highest_rollno_reached=0, current_rollno = 0, outputFormat, invalidRollNumbersFound = 0;
  char command, saveToDisk, filename[128];

start_counting: // This label is only used to restart the input part if the user wants to edit
  while (current_rollno<=MAX_PRESENTY){
    printf("\nIs Roll.no %d present?: ",current_rollno+1);
    scanf(" %c", &command);// space before %c tells scanf to ignore whitespace

    //logic here
    if(command == '!'){
      //remove 1 from highest rollno because its invalid/unassigned
      highest_rollno_reached--;
      break;
    }
    else if (command == 'j' || command =='J'){
      printf("\nEnter Roll.no to jump to :");
      scanf("%d",&jump_no);
      current_rollno=jump_no -1; //-1 for index correction
    }
    else{
      //Add an entry for presenty(1) or absent(2)
      //or invalid(0)
      if (command=='y' || command=='Y'){
        presenty[current_rollno] = 1;
      }
      else if(command=='n' || command=='N'){
        presenty[current_rollno] =2;
      }
      current_rollno++;
    }

    // remember which roll no was highest
    if( current_rollno > highest_rollno_reached)
    {highest_rollno_reached=current_rollno;}

  }

  printf("\nChoose output format: \n1. List \n2. Table (Present only)\n3. Table(All)\nOption: ");
  
  scanf("%d",&outputFormat);
  

  invalidRollNumbersFound = detectUnassignedRollNumbers(presenty, highest_rollno_reached);


  // Output Printing logic
  printf("\n\nResults :  \n------------------\n\n");

  switch(outputFormat){
    case 1:
      outputList(stdout,presenty, highest_rollno_reached);
      break;

    case 2:
      outputTablePresent(stdout,presenty, highest_rollno_reached);
      break;

    case 3:
      outputTablePresent(stdout,presenty, highest_rollno_reached);
      outputTableAbsent(stdout,presenty, highest_rollno_reached);

      if(invalidRollNumbersFound==1)
        outputTableUnassigned(stdout,presenty, highest_rollno_reached);
      break;

    default:
      printf("\nInvalid output format, no output generated");
  }
  if(invalidRollNumbersFound==1){
    printf("\nWARNING: Found invalid roll numbers");
  }
    printf("\nDo you want to edit Attendence?(y/n):");
    scanf(" %c", &command);// space before %c tells scanf to ignore whitespace
    if(command == 'y' || command == 'Y')
      goto start_counting;
    



  printf("\nSave this output to Disk? (y/n):");
  scanf(" %c",&saveToDisk);

  //Write to file if asked to.

  if(saveToDisk=='y'||saveToDisk=='Y'){
    printf("\nEnter file name:");
    scanf("%127s",filename);
    
    FILE* outputFile;
    outputFile = fopen(filename,"w");

    switch(outputFormat){
      case 1:
        outputList(outputFile, presenty, highest_rollno_reached);
        break;

      case 2:
        outputTablePresent(outputFile, presenty, highest_rollno_reached);
        break;

      case 3:
        outputTablePresent(outputFile, presenty, highest_rollno_reached);
        outputTableAbsent(outputFile, presenty, highest_rollno_reached);

        if(invalidRollNumbersFound==1)
          outputTableUnassigned(outputFile, presenty, highest_rollno_reached);
        break;

      default:
      printf("Save Failed! Bad output Format");
    }
    fclose(outputFile);
  }
  return 0;
}

int detectUnassignedRollNumbers(short int array[], int checkUpto){
  int i;
  for(i=0;i<=checkUpto;i++){
    if(array[i] != 1 && array[i] !=2){
      return 1;
    }

  }
  return 0;
}

void outputList(FILE* outfile, short int presenty[], int outUpto){
  
  for(int current_rollno=0; current_rollno<=outUpto; current_rollno++){
    if(presenty[current_rollno] == 1){
      fprintf(outfile, "Roll no %d: Present\n", current_rollno+1);
    }
    else if(presenty[current_rollno] == 2) {
      fprintf(outfile, "Roll no %d: Absent\n", current_rollno+1);
    }
    else{
      fprintf(outfile, "Roll no %d: invalid\n", current_rollno+1);
    }
  }
}

void outputTablePresent(FILE* outfile, short int presenty[], int outUpto){

  fprintf(outfile, "\n├Present:────────────────────────┐\n│ ");
	while((outUpto+1) %10 != 0){outUpto++;}
  for(int current_rollno=0; current_rollno<=outUpto; current_rollno++){
    if(presenty[current_rollno] ==1){
      fprintf(outfile, " %2d", current_rollno+1);
    }
    else{fprintf(outfile, "   ");}
    if((current_rollno+1)%10==0){
      fprintf(outfile, " │\n│ "); //newline every 10 numbers
    }
  }
	fprintf(outfile, "───────────────────────────────┘");
}
void outputTableAbsent(FILE* outfile, short int presenty[], int outUpto){

  fprintf(outfile, "\n├Absent:─────────────────────────┐\n│ ");
	while((outUpto+1) %10 != 0){outUpto++;}
  for(int current_rollno=0; current_rollno<=outUpto; current_rollno++){
    if(presenty[current_rollno] ==2){
      fprintf(outfile, " %2d", current_rollno+1);
    }
    else{fprintf(outfile, "   ");}
    if((current_rollno+1)%10==0){
      fprintf(outfile, " │\n│ "); //newline every 10 numbers
    }
  }
	fprintf(outfile, "───────────────────────────────┘");
}
void outputTableUnassigned(FILE* outfile, short int presenty[], int outUpto){

  fprintf(outfile, "\n├Unassigned:─────────────────────┐\n│ ");
	while((outUpto+1) %10 != 0){outUpto++;}
  for(int current_rollno=0; current_rollno<=outUpto; current_rollno++){
    if(presenty[current_rollno] !=1 && presenty[current_rollno] !=2){
      fprintf(outfile, " %2d", current_rollno+1);
    }
    else{fprintf(outfile, "   ");}
    if((current_rollno+1)%10==0){
      fprintf(outfile, " │\n│ "); //newline every 10 numbers
    }
  }
	fprintf(outfile, "───────────────────────────────┘");
}

