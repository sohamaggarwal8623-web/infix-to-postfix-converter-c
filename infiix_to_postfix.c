#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct stack{
    int size;
    int top;
    char*array;  //making pointer to allocate memory
}stack;


int isfull(stack*s){
    if(s->top==s->size-1){
        return 1;
    }
    else{
        return 0;
    }
}

int isempty(stack*s){
    if(s->top==-1){
        return 1;
    }
    else{
        return 0;
    }
}

void push(stack*s,char  value){
    if(isfull(s)){
      printf("stack overflowed");  
    }
    else{
        s->top=s->top+1;
        s->array[s->top]=value;
    }
}

char pop(stack*s){
    if(isempty(s)){
        return '1';
    }
    else {
        char temp;
        temp= s->array[s->top];
    
        s->top=s->top-1;
        return temp;
    }
}

char stacktop(stack*s){
    return s->array[s->top];
}

 int opeartor(char  ex){
    if(ex=='^'){
        return 3;
    }
    else if(ex=='*'|| ex=='/'){ 
        return 2;
    }
    else if(ex=='+'|| ex=='-'){
        return 1;
    }
    return 0;
}

char* postfixx(stack*s,char * expression,int n){
    char * postfix=(char*)malloc((n+1)*sizeof(char));
    int j=0;
    for(int i=0;expression[i] != '\0';i++){

          if(expression[i]=='('){         // check opening bracket
        push(s,expression[i]);
       }

       else if(expression[i]==')'){        //  check closing bracket
        while(!isempty(s) && stacktop(s)!='('){
        postfix[j]=pop(s);
         j++;
        }
        pop(s);   // poping bracket
        }
    

        else if(opeartor(expression[i])==0){        // check operand
        postfix[j]=expression[i];
        j++;
       }
        
       else if(opeartor(  expression[i])>opeartor(stacktop(s))){
            push(s,expression[i]);
        }
   
     
      else if(opeartor(expression[i])==opeartor(stacktop(s))){ 
        if(expression[i]=='^'){                                     // it's a special case when there exponent
            push(s,expression[i]);  
        }
        else{
             while(!isempty(s) && stacktop(s)!='(' && opeartor(stacktop(s)) >= opeartor(expression[i])){ 
                   
        postfix[j]=pop(s);
        j++;
        }
      }
      push(s,expression[i]);
    }
      else if((opeartor(expression[i])) <= (opeartor(stacktop(s)))){
        while(!isempty(s)&&stacktop(s)!='(' && opeartor(expression[i])<opeartor(stacktop(s))){
        postfix[j]=pop(s);
        j++;

      }
      push(s,expression[i]);  // pushing current expression after poping all smaller precedence elements
    }

     else if (isempty(s)){                        // inserting operator when stack is empty
            push(s,expression[i]);}}




if(isempty(s)){
    return postfix;

}

else{
    while(s->top!=-1){
    postfix[j]=pop(s);
    j++;
   
}}
postfix[j]='\0';
return postfix;
}
       


int main(){

    char expression[]= "(a+b^c*d)*(e+f/g)";
    int n=strlen(expression);
    stack*s=(stack*)malloc(sizeof(stack));
    s->size=n;
    s->top=-1;
    s->array=(char*)malloc(s->size* sizeof(char));

   char* postfix= postfixx(s,expression,n);
printf("%s",postfix);
    return 0;
}