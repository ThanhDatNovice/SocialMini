//----------------------------------------------SOCIAL NETWORK-----------------------------------------------------------------------
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct stt{
	char * content;
	int  like;
	stt * cmt;
	stt * next_stt;
};

struct list_chat;

struct person{
	//main information to create one person.
	char * name;
	char * account;
	char * password;
	
	stt * status;
	
	person ** list_friend;
	int size_friend;
	int valid_friend;
	
	person **list_flower;
	int size_flower;
	int valid_flower;


	person ** list_flowing;
	int size_flowing;
	int valid_flowing;

	list_chat * list_chatting;
	
};					

//											structs for chating of user 

struct old_message{				//oChat = old chatting
	char * message_content;
	person * writer;
	old_message * next_old_message;
};

struct list_chat{			//List chat of user
	person * others_list_chat;
	old_message * history_list_chat;
	list_chat * next_list_chat;
};


person ** data_User = NULL;
int size_User = 5;
int valid_User = 0;

//--------------------------------------------------------------------------------------------------------------------------
											//funtions for string

//funtion delete element
void deleteEnterForString(char name[]){
	size_t size= strlen(name);
	if(name[size -1] == '\n'){
		name[size-1] = '\0';
	}	
}


//funtion to enter name 
char * enter_String(){ 
	char name[50];
	fgets(name, sizeof(name), stdin);
	deleteEnterForString(name);
	int size = strlen(name);
	char * namePointer = (char*)malloc((size + 1) * sizeof(char));
	for(int i = 0; i < size; i ++){
		namePointer[i] = name[i];
	}
	namePointer[size] = '\0';
	return namePointer;
} 

//use string set it to string for name
char* enter_Name(){
	char* hoVaTen = enter_String();
	size_t size = strlen(hoVaTen);
	for(int i = 0; i < size; i++){
		if(i == 0 || hoVaTen[i-1] == 32){	// 32 chinh la Space trong bang ma ASCII
			if(hoVaTen[i] >=97 && hoVaTen[i] <= 122){	//Doi sang ky tu in hoa
				hoVaTen[i] -= 32;
			}	
		}else{
			if(hoVaTen[i] >=65 && hoVaTen[i] <= 90){
				hoVaTen[i] += 32;
			}
		}
	}
	return hoVaTen;
}

int value_of_tring(char * strings){
	int tong = 0;
	
	size_t len = strlen(strings);
	
	for(int i = 0; i < len; i++){
		tong += strings[i];
	}
	
	return tong;
}




//							COMPLETE













//--------------------------------------------------------------------------------------------------------------------------
												//funtions for create allocation memory

//
//create STT
stt * create_new_status(char * content_input){
	stt * newSTT = (stt*)malloc(sizeof(stt));
	newSTT -> content = content_input;
	newSTT -> cmt = NULL;
	newSTT -> like = 0;
	newSTT -> next_stt;
	
	return newSTT;
}


//create node for old massage.
old_message * create_old_message(char * message_content_input, person* writer_input){
	old_message * new_mess = (old_message*)malloc(sizeof(old_message));
	new_mess -> message_content = message_content_input;
	new_mess -> writer = writer_input;
	new_mess -> next_old_message = NULL;

	return new_mess;	
}


list_chat * create_new_list_chat(person * user, person * other_input){
	list_chat * new_list = (list_chat*)malloc(sizeof(list_chat));
	
	new_list -> others_list_chat = other_input;
	new_list -> history_list_chat = NULL;	
	new_list -> next_list_chat = NULL;
	
	return new_list;
}


//funtion use create table for person.
		//try create funtion point to NULL by methods empty.
		void point_to_NULL(person **& table, int size);

person ** create_table(int size){
	person ** table = (person**)malloc(size * sizeof(person*));
	
	point_to_NULL(table, size);

	return table;
	
}



//create new person.
person * create_new_person(char * name_input, char * account_input, char * password_input){
	person * new_person = (person*)malloc(sizeof(person));
	
	new_person -> name = name_input;
	new_person -> account = account_input;
	new_person -> password = password_input;
	
	new_person -> status = NULL;
	
	new_person -> list_friend = NULL;
	new_person -> size_friend = 10;
	new_person -> valid_friend = 0;

	
	new_person -> list_flower = NULL;
	new_person -> size_flower = 10;
	new_person -> valid_flower = 0;

	new_person -> list_flowing = NULL;
	new_person -> size_flowing = 10;
	new_person -> valid_flowing = 0;
	
	new_person -> list_chatting = NULL;

	return new_person;
}

												




//							COMPLETE





//--------------------------------------------------------------------------------------------------------------------------
												//funtions for processing Link List

list_chat* search_list_chat(list_chat* list_of_you, person* other){
	
	char * account_other = other -> account;
	
	list_chat * temp = list_of_you;
	while(temp != NULL){
		if(strcmp(temp -> others_list_chat -> name, account_other) == 0){
			return temp;
		}
		temp = temp -> next_list_chat;
	}
	return NULL;
}




//--------------------------------------------------------------------------------------------------------------------------
												//funtions for processing hashtable
void point_to_NULL(person **& table, int size ){
	for(int i = 0; i < size; i ++){
		table[i] = NULL;
	}
}

int hash(int data, int size){
	return data % size;
}

int collision_find_new_index(person ** table, int size, int index){
	int x = 1;
	while(table[index] != NULL){
		index = hash(index + x * 11, size);
		x++;
	}
	return index;
}


//funtion give index (include: hash funtion and collision funtion).					[!]If create new user for dataUser, string in funtion is account. Else creat to list friend or flower or flowing, string in funtion is name
int collapse_find_new_index(int data_of_strings, person ** table, int size){
	int index = hash(data_of_strings, size);
	if(table[index] != NULL){
		index = collision_find_new_index(table, size, index);
	}
	return index;
}



//funtion for collision when search in list dataUser				[!]string is used to fin in funtion is account
int collision_search_by_account(char * account_input, person ** table, int size, int index){
	int x = 1;
	while(table[index] != NULL){
		index = hash(index + x * 11, size);
		if(table[index] != NULL && strcmp(table[index] -> account, account_input) == 0){
			return index;
		}
		x++;
	}
	return -1;
}


//funtion give index for search(include: hash funtion and collision funtion).
int collapse_search_by_account(int value_of_account, char * account_input, person ** table, int size){
	int index = hash(value_of_account, size);
	if(table[index] != NULL){
		if(strcmp(table[index] -> account, account_input) != 0){
			index = collision_search_by_account(account_input, table, size, index);
		}
		return index;
	}else{
		return -1;
	}
}



//funtion for collision when search friend, flower, flowing.				[!]string is used to fin in funtion is name of user
int collision_search_by_name(char * name_input, person ** table, int size, int index){
	int x = 1;
	while(table[index] != NULL){
		index = hash(index + x * 11, size);
		if(strcmp(table[index] -> name, name_input) == 0){
			return index;
		}
		x++;
	}
	return -1;
}


//funtion give index for search(include: hash funtion and collision funtion).
int collapse_search_by_name(int value_of_name, char * name_input, person ** table, int size){
	int index = hash(value_of_name, size);
	if(table[index] != NULL){
		if(strcmp(table[index] -> name, name_input) == 0){
			index = collision_search_by_name(name_input, table, size, index);
		}
		return index;
	}else{
		return -1;
	}
}



//funtion for size of table and element of table
int load_factor(int size, int element){
	float result = (float)element / size;
	if(result < 0.5){
		return 1;
	}else return 0;
}


//funtion rehash from old table to new table)
void re_hash(person **& oldT, int oldSize, person **& newT, int newSize){
	for(int i  = 0; i < oldSize; i ++){
		if(oldT[i] != NULL){
			int index = collapse_find_new_index(value_of_tring(oldT[i] -> account), newT, newSize);
			newT[index] = oldT[i];
		}
	}
}



//funtion upsize for table
person ** up_size_table(person ** table, int &size){
	int oldSize = size;
	size *= 2;
	person ** tempTable = create_table(size);
	re_hash(table, oldSize, tempTable, size);
	return tempTable;
}


//							COMPLETE








//--------------------------------------------------------------------------------------------------------------------------
												//funtions for add to list

//funtion use to add new message of 2 user
void add_to_old_message(list_chat *& list, char * message_content_input, person * writer_input){
	
	//	Assign address/alocation for new_mess by funtion create_old_message.
	old_message * new_mess = create_old_message(message_content_input, writer_input);
	
	//assign new_mess is list if list null;
	if(list -> history_list_chat == NULL){
		list -> history_list_chat = new_mess;
	}else{
		old_message * temp = list -> history_list_chat;
		
		while(temp -> next_old_message != NULL){
			temp = temp -> next_old_message;
		}
		
		temp -> next_old_message = new_mess;
	}
}



//funtion use add new list message of user
list_chat * add_to_list_chat_of_user(person * user, person * other_input){
	list_chat * new_element = create_new_list_chat(user, other_input);
	
	if(user -> list_chatting == NULL){
		user ->list_chatting = new_element;
	}else{
		list_chat * temp = user -> list_chatting;
		
		while(temp -> next_list_chat != NULL){
			temp = temp -> next_list_chat;
		}
		
		temp -> next_list_chat = new_element;
	}
	return new_element;
}



void assign_list_chat(person * you, person * other, list_chat * list_of_you){
	list_chat * list_of_other = add_to_list_chat_of_user(other, you);
	list_of_other -> history_list_chat = list_of_you -> history_list_chat;
	if(other -> list_chatting == NULL){
		other -> list_chatting = list_of_other;
	}else{
		list_chat * temp = other -> list_chatting ;
		while(temp -> next_list_chat != NULL){
			temp  =  temp -> next_list_chat;
		}
		temp -> next_list_chat = list_of_other;
	}
}



//funtion use add status for use but can add comment for status.
void add_status_for_user(person * user, char * content_input){
	stt * newSTT = create_new_status(content_input);
	
	if(user -> status == NULL){
		user -> status = newSTT;
	}else{
		stt * temp = user -> status;
		
		while(temp -> next_stt != NULL){
			temp = temp -> next_stt;
		}
		
		temp -> next_stt = newSTT;
	}
}

void register_account(person **& table, int size, int &valid){
	
	printf("\n------------------------------------------------------------\n");
	printf("\n\t\t\t\tRegister");
	int loop = 0;
	char * account_input = NULL;
	char * password_input = NULL;
	char * name_input = NULL;
	
	//input account, password, name.
	do{
		
		printf("\nAccount: ");
		account_input = enter_String();
		
		printf("\nPassword: ");
		password_input = enter_String();
		
		if(table != NULL){
			int result_of_check_account = collapse_search_by_account(value_of_tring(account_input), account_input, table, size);
			if(result_of_check_account != -1){
				printf("\n\t[!]Account already taken.");
				printf("\n\tyou must trying again");
				loop = 1;
				
				continue;
			}	
		}else{
			table = create_table(size);
		}
				
		printf("\nName: ");
		name_input = enter_Name();
		loop = 0;
		
	}while(loop == 1 );
	
	//use hashtable to arrange index for table
	
	int index = collapse_find_new_index(value_of_tring(account_input), table, size);		//value_of_string is used is value of account. if add to list friend, ... is use name
	table[index] = create_new_person(name_input, account_input, password_input);
	valid ++;
	
	if(load_factor(size, valid) == 0){
		up_size_table(table, size);
	}
}



//funtion use add user to list friend or flower or flowing.
void add_to_table(person **& table, int size, int &valid){

	int loop = 0;
	char * account_input; 
	int index_new_address;
	int index_of_data_User;

	do{
		printf("\nAccount:");
		account_input = enter_Name();
		if(table != NULL){
			
			//find in table (friend, flowing, flower) if survival is enter again.
			if(collapse_search_by_account(value_of_tring(account_input), account_input, table, size) != -1){
				printf("\n\n[!] Cound add. User is survival in List.");
				loop = 1;
				continue;
			}	
		}else{
			table = create_table(size);
		}
		loop = 0;
	}while(loop == 1);

	//find new index in List(friend, flower, flowing
	index_new_address = collapse_find_new_index(value_of_tring(account_input), table, size);

	//find index user return address for index_new_address
	index_of_data_User = collapse_search_by_account(value_of_tring(account_input), account_input, data_User, size_User);

	//assign address
	table[index_new_address] = data_User[index_of_data_User];

	valid ++;
	
	if(load_factor(size, valid)  == 0){
		up_size_table(table, size);
	}
	
}


//funtion use add user to list friend or flower or flowing.
void add_to_table_identify_other(person * other, person **& table, int size, int &valid){

	char * account_input = other -> account; 
	int index_new_address;
	int index_of_data_User;
	
	if(table == NULL){
		table = create_table(size);
	}else{
		//find in table (friend, flowing, flower) if survival is enter again.
		if(collapse_search_by_account(value_of_tring(account_input), account_input, table, size) != -1){
			printf("\n\n[!] Cound add. User is survival in List.");
			return;	
		}
	}
	

	//find new index in List(friend, flower, flowing
	index_new_address = collapse_find_new_index(value_of_tring(account_input), table, size);

	//find index user return address for index_new_address
	index_of_data_User = collapse_search_by_account(value_of_tring(account_input), account_input, data_User, size_User);

	//assign address
	table[index_new_address] = data_User[index_of_data_User];

	valid ++;
	
	if(load_factor(size, valid)  == 0){
		up_size_table(table, size);
	}
	
}




//							COMPLETE



//--------------------------------------------------------------------------------------------------------------------------
												//funtions for print lists

void delete_out_list(char* account_other, person ** list, int size, int &valid){
	if(list == NULL){
		printf("\n\t\t[!]List is EMPTY coundn't DELETE");
	}else{
		int index = collapse_search_by_account(value_of_tring(account_other), account_other, list, size);		
	
		if(index == -1){
			printf("\n\t\t[!]User: %s don't survival in list or you enter data is wrong.", account_other);
		}else{
			list[index] = NULL;
			valid--;
		}
	}	
}










//							COMPLETE



//--------------------------------------------------------------------------------------------------------------------------
												//funtions for print lists


		// in spite of funtion don't print relationship but funtion return answer from relationship.

int return_relationship(person * you, char * account_user){
	int result;

	if(you -> list_friend != NULL && collapse_search_by_account(value_of_tring(account_user), account_user, you -> list_friend, you -> size_friend) != -1){

		result = 1;					//1 => both you and other is friend
		
	}else if(you -> list_flowing != NULL && collapse_search_by_account(value_of_tring(account_user), account_user, you -> list_flowing, you -> size_flowing) != -1){

		result = 2;					//2 => you flowing other

	}else if(you -> list_flower != NULL && collapse_search_by_account(value_of_tring(account_user), account_user, you -> list_flower, you -> size_flower) != -1){

		result = 3;					//3 => other flowing you

	}else{

		result = 4;					//4 => you and other is not friend and you don't flow other and other, too.

	}

	return result;
}

void print_relationship_of_user(person * you, person * other){
	puts(other -> name);
	int result = return_relationship(you, other -> account);
	if(result == 1){
		printf("\nFriend");
		
	}else if(result == 2){
		printf("\nFlowing");
		
	}else if(result == 3){
		printf("\nFlower");
		
	}else{
		printf("\nAdd friend");
		
	}
	printf("\t\tchat");
		
}

void print_old_message(old_message * history, person * other){
	old_message * temp = history;
	while(temp != NULL){
		printf("\n");
		if(temp -> writer != other){		//if	your'message 
			printf("\t\t\t");
		}
		printf("\n%s", temp -> message_content);
		
		temp = temp -> next_old_message;
	}
}



void print_list_chat(person * p){
	list_chat * temp = p -> list_chatting;
	while(temp != NULL){

		//print name of other
			
//		puts(temp -> others_list_chat -> name);

		printf("%s (Account: %s)\n", temp -> others_list_chat -> name, temp -> others_list_chat -> account);

		//print new message with other
		
		old_message * temp_old_mess = temp -> history_list_chat;
		
		while(temp_old_mess -> next_old_message != NULL){
			temp_old_mess = temp_old_mess -> next_old_message;
		}
		
		printf("\t_");
		puts(temp_old_mess -> message_content);
		
		printf("\n");
		
		temp = temp -> next_list_chat;
	}
}


//funtion print name of persons in list(can use for data_User or list friend or flower or flowing) 
void print_table(person ** list, int size, int valid){
	if(list == NULL || valid == 0){
		printf("\n\t\t\tEMPTY");
	}else{
		for(int i = 0; i < size; i ++){
			if(list[i] != NULL){
				printf("_");
				puts(list[i] -> name);
			}
		}
	}
	
}


void print_status(stt * status, int tab){
	stt * temp = status;
	while(temp != NULL){
		printf("\n");
		for(int i = 0; i < tab; i++){
			printf("\t");
		}
		puts(temp -> content);
		printf("Like: %d\t\tComment\t\tShare", temp -> like);
		
		if(temp -> cmt != NULL){
			print_status(temp -> cmt, tab + 1);
		}
	}	
	return;
}


		//print profile is name, relationship and list status.
void print_profile(person * you, person * other){
	printf("\n\n_______________________________________________________________________________________________________________________________\n");
	printf("\n\nUser: ");
	if(other != you){
		print_relationship_of_user(you, other);
	}else{
		puts(you -> name);
	}
	print_status(other -> status, 0);
}




//--------------------------------------------------------------------------------------------------------------------------
												//Main FUNTIONS for User to use


//funtion for user search others user and return addressing for pointer. (can search in list friend or flower or flowing and data_User)
person * search_user(person * you, person ** list, int size){
	char * account_input = NULL;
	printf("\nEner account of user: ");
	account_input = enter_String();
	int index = collapse_search_by_account(value_of_tring(account_input), account_input, list, size);
	if(index != -1){
//		print_relationship_of_user(you, list[index]);
//		
		print_profile(you, list[index]);
		return list[index];	
	}else{
		return NULL;
	}
	
}


void delete_out_list();

void add_friend_with_other(person * you, person* other){
	
	int status = return_relationship(you, other -> account);
	int index;
	
	if(status == 1){
		printf("\nYou and %s is friend.", other -> name);
		return;
	}else if(status == 2){
		printf("\nYou is flowing %s.", other -> name);
		
	}else if(status == 3){	//rule: other is flowing you.
	
		//processing of you
		
			//detele other out list flower of you
			
//		int index_flower = collapse_search_by_account(value_of_tring(other -> account),other  -> account, you -> list_flower, you -> size_flower);
//		you -> list_flower[index_flower] = NULL;		

		delete_out_list(other -> account, you -> list_flower, you -> size_flower, you -> valid_flower);

			//add other to list friend of you
			
		add_to_table_identify_other(other, you -> list_friend, you -> size_friend, you -> valid_friend);
	
		//processing of other
		
			//detele you out list flowwing of other

//		int index_flowing = collapse_search_by_account(value_of_tring(you -> account),you  -> account, other -> list_flowing, you -> size_flowing);
//		other -> list_flowing[index_flowing] = NULL;		

		delete_out_list(you -> account, other -> list_flowing, other -> size_flowing, other -> valid_flowing);


			//add you to list friend of other	
					
		add_to_table_identify_other(you, other -> list_friend, other -> size_friend, other -> valid_friend);

	}else{			//rule: both you and other is not friend and not flowing and not flower.
		
		//add other user to list flowing of you
				
		add_to_table_identify_other(other, you -> list_flowing, you -> size_flowing, you -> valid_flowing);

		
		//add information of you to list flower of other

		add_to_table_identify_other(you, other -> list_flower, other -> size_flower, other -> valid_flower);

	}
	
	
}



void active_to_other(person * you, person* other){
	int relationship = return_relationship(you, other -> account);
			
	int loop = 1;
	int rule_1;
	
	while (loop == 1){
		printf("\n\n_What do you want\n");

		if(relationship == 1){
			printf("\n1/Unfriend");
					
			rule_1 = 1;
		}else if(relationship == 2){
			printf("\n1/Unflowing");
					
			rule_1 = 2;					
		}else if(relationship == 1){
			printf("\n1/Delete flower");
		
			rule_1 = 3;					
		}else{
			printf("\n1/Add friend");
		
			rule_1 = 4;					
		}

		printf("\n2/Chat");
		printf("\n0/back");
		

		int choose;
		printf("\n\t_choose: ");
		scanf("%d", &choose);
		
		if(choose == 1){
			if(rule_1 == 1){
				delete_out_list(other -> account, you -> list_friend, you -> size_friend, you -> valid_friend);
			}else if(rule_1 == 2){
				delete_out_list(other -> account, you -> list_flowing, you -> size_flowing, you -> valid_flowing);
			}else if(rule_1 == 3){
				delete_out_list(other -> account, you -> list_flower, you -> size_flower, you -> valid_flower);
			}else if(rule_1 == 4){
				add_friend_with_other(you, other);
			}		
		}else if(choose == 2){
			list_chat * list = search_list_chat(you -> list_chatting, other);
			
			if(list == NULL){
				list = add_to_list_chat_of_user(you, other);	
				assign_list_chat(you, other, list);			
			}
			
			
			
			list_chat * list_of_other = search_list_chat(other -> list_chatting, you);

			if(list_of_other == NULL){
				other -> list_chatting = add_to_list_chat_of_user(other, you);
				other -> list_chatting = list;
			
//				assign_list_chat(other, you, list);
			}
			
			print_old_message(list -> history_list_chat, list -> others_list_chat);
			
			getchar();
			printf("\n#Enter message: ");
			char * message_content = enter_String();
			
			add_to_old_message(list, message_content, you);
		}else if(choose == 0){
			return;
		}	
	}
}

void active_user(person * you){
	
	int loop = 1;
	do{
		printf("\n____________________________________________________________\n");
		printf("\n\n1/Search");
		printf("\n2/Chat");
		printf("\n3/Friend");
		printf("\n4/Flowing");
		printf("\n5/Flower");
		printf("\n0/Log out");
		
	
		int choose;
		printf("\nChoose: ");
		scanf("%d", &choose);
		if(choose == 1){
			//user is unsurvival
			
			getchar();
			person * other = search_user(you, data_User, size_User);
		
			if(other == NULL){				//won't have rule different NULL cause in funtion (search_user) haven print name and relationship.
				printf("\n[!]User unsurvival or you enter name is wrong.");
			
			}else{
				active_to_other(you, other);
			}
		}else if(choose == 2){
			print_list_chat(you);
			printf("\n\t[!]If you want to chatting. You let's search account before chat to their");

		}else if(choose == 3){
			printf("\n\n\t\t\tLIST FRIEND\n");
			print_table(you -> list_friend, you -> size_friend, you -> valid_friend);

		}else if(choose == 4){
			printf("\n\n\t\t\tLIST FLOWING\n");
			print_table(you -> list_flowing, you -> size_flowing, you -> valid_flowing);

		}else if(choose == 5){
			printf("\n\n\t\t\tLIST FLOWER\n");
			print_table(you -> list_flower, you -> size_flower, you -> valid_flower);
			
		}else if(choose == 0){
			return;
		}
		
	}while(loop == 1);

}



void log_in(){
	char * account_input;
	char * password_input;
	int loop = 0;
	do{
		printf("\n\nAccount: ");
		account_input  = enter_String();
		printf("\nPassword ");
		password_input  = enter_String();
		
		int index = collapse_search_by_account(value_of_tring(account_input), account_input, data_User, size_User);
		
		if(index == -1){
			printf("\n[!]Enter account or password are wrong.");
			loop = 1;
		}else{
			if(strcmp(password_input, data_User[index] -> password) == 0){
				print_profile(data_User[index], data_User[index]);
				loop = 0;
				active_user(data_User[index]);
			}else{
				printf("\n[!]Enter account or password are wrong.");
				loop = 1;
			}
		}
		
	}while(loop == 1);
	
}


int main(){
	int * loop = NULL;
	while(loop == NULL){
		printf("\n\n\n\t\t\tMENU");
		printf("\n1/Log in");
		printf("\n2/register account");
		printf("\n3/QUIT");
		
		printf("\nChoose: ");
		
		int choose;
		scanf("%d", &choose);
	
		if(choose == 1){
			if(valid_User == 0){
				printf("\n\n\t\t[!]Could not log in sever.data user is empty");
			}else{
				getchar();
				log_in();	
			}
			
		}else if(choose == 2){
			getchar();
			register_account(data_User, size_User, valid_User);
		}else if(choose == 3){
			printf("\n\t\t\tEnd~");
			return 0;
		}else{
			printf("\ninput data is wrong. you must try again.");
		}
		
	}
}
