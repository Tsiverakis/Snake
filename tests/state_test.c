//////////////////////////////////////////////////////////////////
//
// Test για το state.h module
//
//////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <math.h>
#include "../include/acutest.h"
#include "../include/ADTVector.h"			// Απλή βιβλιοθήκη για unit testing

#include "../include/state.h"

struct state {
	Vector objects;			// περιέχει στοιχεία Object (μήλα, αετοί)
	struct state_info info;	// Γενικές πληροφορίες για την κατάσταση του παιχνιδιού
	int frame_counter;      // Μετρητής frames
};

///// Βοηθητικές συναρτήσεις ////////////////////////////////////////
//
// Ελέγχει την (προσεγγιστική) ισότητα δύο double
// (λόγω λαθών το a == b δεν είναι ακριβές όταν συγκρίνουμε double).
static bool double_equal(double a, double b) {
	return fabs(a-b) < 1e-6;
}

static Object create_object(ObjectType type, Vector2 position, double size, Direction direction) {
	Object obj = malloc(sizeof(*obj));
	obj->type = type;
	obj->position = position;
	obj->size = size;
	obj->direction = direction;
	return obj;
}

// Ελέγχει την ισότητα δύο διανυσμάτων
static bool vec2_equal(Vector2 a, Vector2 b) {
	return double_equal(a.x, b.x) && double_equal(a.y, b.y);
}

// Επιστρέφει τη θέση του κεφαλιού του φιδιού
static Vector2 snake_head_pos(State state) {
	List snake = state_info(state)->snake;
	return *(Vector2*)list_node_value(snake, list_last(snake));
}

static void remove_object(Vector vec, int pos) {
    int size = vector_size(vec);

    if (pos < 0 || pos >= size) {//an to pos den einai thesh toy vector tote den kanei tipota
        return;
    }

    for (int i = pos; i < size - 1; i++) { //paei ola ta stoixeia toy vector mia thesh aristera
        Pointer next_value = vector_get_at(vec, i + 1);
        vector_set_at(vec, i, next_value);
    }

    vector_remove_last(vec); //afairei to teleytaio stoixeio
}

static void snake_move_test(KeyState keys,State state){
	keys->right= true;
	if(keys->right && state->info.snake_direction != LEFT){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++){
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι
		}

		TEST_ASSERT( state->info.snake_direction == RIGHT);
		
	}else if(keys->right && state->info.snake_direction == LEFT){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

		TEST_ASSERT( state->info.snake_direction == LEFT);
	}
	keys->right = false;

	keys->up = true;
	if(keys->up && state->info.snake_direction != DOWN){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++){
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι
		}
		TEST_ASSERT( state->info.snake_direction == UP);
	}else if(keys->up && state->info.snake_direction == DOWN){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

		TEST_ASSERT( state->info.snake_direction == DOWN);
	}
	keys->up = false;

	keys->left= true;
	if(keys->left && state->info.snake_direction != RIGHT){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

		TEST_ASSERT( state->info.snake_direction == LEFT);
	}else if(keys->left && state->info.snake_direction == RIGHT){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

		TEST_ASSERT( state->info.snake_direction == RIGHT);
	}
	keys->left = false;
	
	keys->down= true;
	if(keys->down && state->info.snake_direction != UP){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

		TEST_ASSERT( state->info.snake_direction == DOWN);
	}else if(keys->down && state->info.snake_direction == UP){
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

		TEST_ASSERT( state->info.snake_direction == UP);
	}
	keys->down = false;
}

static void object_number_test(State state,KeyState keys){
	double b,distance;
	Vector2 head_pos= snake_head_pos(state);
	for(int i =0; i<vector_size(state->objects); i++){
		Object obj = vector_get_at(state->objects,i);
		b = (obj->position.x - head_pos.x) * (obj->position.x - head_pos.x) + (obj->position.y - head_pos.y) * (obj->position.y - head_pos.y);
		distance= sqrt(b);//briskei thn apostash toy head me to object
		if(distance <= MAX_DIST && (obj->type == EAGLE || obj->type == APPLE)){//an einai entos toy max dist 
			remove_object(state->objects,i);//afairei to object
		}
	}

	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι


	int apples=0,eagles=0;
	for(int i = 0; i < vector_size(state->objects); i++){//prospelash twn objects
		Object obj = vector_get_at(state->objects,i);
		b = (obj->position.x - head_pos.x) * (obj->position.x - head_pos.x) + (obj->position.y - head_pos.y) * (obj->position.y - head_pos.y);
		distance= sqrt(b);//briskei thn apostash toy head me to object
		if(distance <= MAX_DIST){//an einai entos toy max dist metraei to object
			if(obj->type == EAGLE){
				eagles++;
			}else{
				apples++;
			}
		}
	}

	TEST_ASSERT(apples >= MIN_APPLES_NUM);
	TEST_ASSERT(eagles >= MIN_EAGLES_NUM);
}

static void eagle_move_test(State state, KeyState keys){
	Vector objects_before= vector_create(0,NULL);//dhmioyrgia enos vector gia na krataei ta proigoymena position etsi wste na mporesei na ginei h sygrhsh
	Object obj1;//bohthitika objects gia arxikopoihsh kai sygrhsh
	Object obj2 = malloc(sizeof(*obj1));
	for(int i =0; i<vector_size(state->objects); i++){//ginetai prospelash twn objects
		obj1 = vector_get_at(state->objects,i);
		*obj1 = *obj2;
		vector_insert_last(objects_before, obj2);//antigrafontai ta objects sto kainoyrio vector
	}
	
	TEST_ASSERT(vector_size(objects_before) == vector_size(state->objects));//sigoyreyei oti antigraftike olo to vector

	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
			state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	
	for(int i =0; i<vector_size(objects_before); i++){//ginetai prospelash toy kainoyrgioy vector gia sto state->objects mporei na exoyn prostethei kainoyrgia objects kai na mhn leitoyrghsei swsta h for loop
		obj1 = vector_get_at(state->objects,i);
		obj2 = vector_get_at(objects_before,i);

		if(obj1->type == EAGLE && obj2->type == EAGLE){//an ta object einai eagle
			TEST_ASSERT(!vec2_equal(obj1->position, obj2->position));//ginetai o elenxos oti exei allajei to position toys
		}
	}

	vector_destroy(objects_before);//apodesmeyetai h mnhmh toy objects_before
	return;
}

static void check_collisions(State state, KeyState keys){
	//elenxos gia ta mhla
	int score_before = state->info.score;//krataei dedomena prin thn sygroysh gia na ginei o elenxos
	int snake_size_before = list_size(state->info.snake);
	Vector2 apple_position = snake_head_pos(state);//ftiaxnei ena apple se katallhlh thesh gia na sygroystei me to snake
	apple_position.y += SNAKE_SIZE; // to y toy apple ebgene snake_size pio mikro sto y opote prosthetw snake size gia na ginei to collision
	Object testing_apple = create_object(APPLE,apple_position,APPLE_SIZE,LEFT);
	vector_insert_last(state->objects,testing_apple);
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
		state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	TEST_ASSERT(vec2_equal(snake_head_pos(state),testing_apple->position));//elenxei oti sygroysthkane
	TEST_ASSERT(state->info.score == score_before +1);//elenxoi oti ola ekanan update
	TEST_ASSERT(list_size(state->info.snake) == snake_size_before +1);


	//elenxos gia thn sygroysh me snake part
	keys->left = true;//ginontai oi parakatw allages sto snake direction etsi wste na kanei enan kyklo kai na sygroystei me kapoio snake part
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
		state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	keys->left = false;
	
	TEST_ASSERT(snake_head_pos(state).x == 0);
	keys->up = true;
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
		state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	keys->up = false;
	
	TEST_ASSERT(snake_head_pos(state).x == 0);
	keys->right = true;
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
		state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	keys->right = false;
	
	TEST_ASSERT(snake_head_pos(state).x == 0);
	Vector2* test;
	Vector2 head_pos = snake_head_pos(state);
	ListNode node;
	int flag= 0;
	for(int i =0; i< list_size(state->info.snake) - 1; i++){
		if( i == 0){
			node = list_first(state->info.snake);
		}else{
			node = list_next(state->info.snake,node);
		}
		test = list_node_value(state->info.snake,node);
		if(CheckCollisionCircles(*test,SNAKE_SIZE/2,head_pos,SNAKE_SIZE/2)){//elenxei an sygroysthke me kapio snake part
			flag = 1;
			break;
		}
	}
	
	TEST_ASSERT(flag == 1);
	TEST_ASSERT(!state->info.playing);//elenxei oti h state update blepei to collision kai to playing ginetetai false

	//elenxos ths synarthshs enter
	keys->enter = true;
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
		state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	TEST_ASSERT(state->info.playing);//elenxos ths allaghs toy playing apo thn synarthsh enter
	TEST_ASSERT(state->info.snake_direction == RIGHT);
	TEST_ASSERT(snake_head_pos(state).x == 20);//elenxos ths arxikopoihshs toy snake sthn arxh (to 20 einai meta thn kinhsh toy snake size pros right)
	TEST_ASSERT(snake_head_pos(state).y == 0);

	//elenxos gia sygroysh me eagle
	Vector2 eagle_position = snake_head_pos(state);//dhmioyrgei ena eagle kai kanei force ena collision me to ta to topothetei panw sto snake
	Object testing_eagle = create_object(EAGLE,eagle_position,EAGLE_SIZE,LEFT);
	vector_insert_last(state->objects,testing_eagle);
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
		state_update(state, keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	TEST_ASSERT(!state->info.playing);//elenxei oti h state update blepei to collision kai to playing ginetetai false
	return;
}
/////////////////////////////////////////////////////////////////////


void test_state_create() {
	State state = state_create();
	TEST_ASSERT(state != NULL);

	StateInfo info = state_info(state);
	TEST_ASSERT(info != NULL);

	TEST_ASSERT(info->playing);
	TEST_ASSERT(!info->paused);
	TEST_ASSERT(info->score == 0);
	//TEST_ASSERT(state->game_over);

	// Αρχική θέση φιδιού
	TEST_ASSERT( vec2_equal( snake_head_pos(state), (Vector2){0,0}) );

	TEST_ASSERT(info->snake_direction == RIGHT);

	TEST_ASSERT(MIN_APPLES_NUM);
	TEST_ASSERT(MIN_EAGLES_NUM);
	int apples = 0, eagles = 0;
	for (int i =0; i < vector_size(state->objects); i++){
		Object a = vector_get_at(state->objects,i);
		if(a->type == APPLE){
			apples++;
		}
		else if(a->type == EAGLE){
			eagles++;
		}
	}
	TEST_ASSERT(apples >= MIN_APPLES_NUM);
	TEST_ASSERT(eagles >= MIN_EAGLES_NUM);

	
}

void test_state_update() {
	State state = state_create();
	TEST_ASSERT(state != NULL && state_info(state) != NULL);
	
	// Πληροφορίες για τα πλήκτρα (αρχικά κανένα δεν είναι πατημένο)
	struct key_state keys = { false, false, false, false, false, false };
	

	// Χωρίς κανένα πλήκτρο, το φίδι μετακινείται προς τα δεξιά
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
		state_update(state, &keys);	// χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι

	TEST_ASSERT( vec2_equal( snake_head_pos(state), (Vector2){SNAKE_SIZE,0}) );
	TEST_ASSERT( state_info(state)->snake_direction == RIGHT );


	//elenxoi gia thn swsth epilogh ths kateythinshs
	snake_move_test(&keys,state);

	//elenxos gia ta min apple num kai min eagle num
	object_number_test(state,&keys);
	
	//elenxos gia thn kinhsh twn eagles
	eagle_move_test(state,&keys);

	//elenxos gia ta collisions
	check_collisions(state, &keys);


}
	// Προσθέστε επιπλέον ελέγχους
	void test_state_objects () {
		List so=list_create(NULL);
		TEST_ASSERT(so!=NULL);//elenxei an to list kanei allocate swsta
		//elenxos 1 gia ta objects
		Vector2 top_left = {3,6};//arxikopoihsh twn top left kai top right
		Vector2 bottom_right = {5,8};
		for(int i=0; i< list_size(so); i++){//elenxei olh th lista me ta objects na einai mesa sta oria
			ListNode node = NULL;
			if(i==0){
				 node = list_first(so);
			}else{
				 node = list_next(so, node);
			}
			Object a = list_node_value( so, node );
			TEST_ASSERT(top_left.x <= a->position.x && top_left.y <= a->position.y && bottom_right.x >= a->position.x && bottom_right.y >= a->position.y);
			
		}
		//elenxos 2 gia ta objects
		top_left = (Vector2){24,13};//arxikopoihsh twn top left kai top right
		bottom_right = (Vector2){56,89};
		for(int i=0; i< list_size(so); i++){//elenxei olh th lista me ta objects na einai meda sta oria
			ListNode node = NULL;
			if(i==0){
				 node = list_first(so);
			}else{
				 node = list_next(so, node);
			}
			Object a = list_node_value(so, node );
			TEST_ASSERT(top_left.x <= a->position.x && top_left.y <= a->position.y && bottom_right.x >= a->position.x && bottom_right.y >= a->position.y);
		}
	}



// Λίστα με όλα τα tests προς εκτέλεση
TEST_LIST = {
	{ "test_state_create", test_state_create },
	{ "test_state_update", test_state_update },
	{ "test_state_objects", test_state_objects },

	{ NULL, NULL } // τερματίζουμε τη λίστα με NULL
};
