
#include <stdlib.h>

#include "../include/ADTVector.h"
#include "../include/ADTList.h"
#include "../include/state.h"


// Οι ολοκληρωμένες πληροφορίες της κατάστασης του παιχνιδιού.
// Ο τύπος State είναι pointer σε αυτό το struct, αλλά το ίδιο το struct
// δεν είναι ορατό στον χρήστη.

struct state {
	Vector objects;			// περιέχει στοιχεία Object (μήλα, αετοί)
	struct state_info info;	// Γενικές πληροφορίες για την κατάσταση του παιχνιδιού
	int frame_counter;      // Μετρητής frames
};


// Bοηθητικές συναρτήσεις /////////////////////////////////////////////////////////////////////////////////
//
// Δημιουργεί και επιστρέφει ένα αντικείμενο
static Object create_object(ObjectType type, Vector2 position, double size, Direction direction) {
	Object obj = malloc(sizeof(*obj));
	obj->type = type;
	obj->position = position;
	obj->size = size;
	obj->direction = direction;
	return obj;
}

// Δημιουργεί και επιστρέφει ένα διάνυσμα
static Vector2* create_vector(Vector2 value) {
	Vector2* res = malloc(sizeof(*res));
	*res = value;
	return res;
}

// Επιστρέφει ένα διάνυσμα μετατοπισμένο κατά distance στην κατεύθυνση dir σε σχέση με το vec
static Vector2 move_in_direction(Vector2 vec, Direction dir, float distance) {
	Vector2 res = vec;
	switch (dir) {
	    case UP:    res.y -= distance; break;
	    case DOWN:  res.y += distance; break;
	    case RIGHT: res.x += distance; break;
	    case LEFT:  res.x -= distance; break;
	}
	return res;
}

// Επιστρέφει τη θέση του κεφαλιού του φιδιού
static Vector2 snake_head_pos(List snake) {
	return *(Vector2*)list_node_value(snake, list_last(snake));
}

// Επιστρέφει έναν τυχαίο πραγματικό αριθμό στο διάστημα [min,max]
static double randf(double min, double max) {
	return min + (double)rand() / RAND_MAX * (max - min);
}

// Επιστρέφει έναν τυχαίο ακέραιο αριθμό στο διάστημα [min,max]
static int randi(int min, int max) {
	return min + rand() % (max - min + 1);
}

// Δημιουργεί num αντικείμενα σε τυχαία απόσταση από το φίδι, και με τυχαία κατεύθυνση κίνησης
static void add_random_objects(State state, ObjectType type, int num) {
	Vector2 head_pos = snake_head_pos(state->info.snake);
   
	for (int i = 0; i < num; i++) {
	    // Τυχαία θέση και κατεύθυνση
	    Vector2 position = move_in_direction(head_pos, randi(0, 3), randf(MIN_DIST, MAX_DIST));
	    Direction dir = randi(0, 3);

	    int size = type == APPLE ? APPLE_SIZE : EAGLE_SIZE;
	    Object obj = create_object(type, position, size, dir);
	    vector_insert_last(state->objects, obj);
	}
}
/////////////////////////////////////////////////////////////////////////////////////////////////////


// Δημιουργεί και επιστρέφει την αρχική κατάσταση του παιχνιδιού

State state_create() {
	// Δημιουργία του state
	State state = malloc(sizeof(*state));

	// Γενικές πληροφορίες
	state->info.playing = true;			// Το παιχνίδι ξεκινάει αμέσως
	state->info.paused = false;			// Χωρίς να είναι paused
	state->info.score = 0;				// Αρχικό σκορ 0
	state->frame_counter = 0;			// Αρχικό frame 0
	state->info.game_over = false;
	// Δημιουργούμε το φίδι
	state->info.snake = list_create(free);													// αυτόματη αποδέσμευση μνήμης
	list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){0, 0}));			// κεφάλι
	list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){-SNAKE_SIZE, 0}));// ουρά

	state->info.snake_direction = RIGHT;	// Αρχική κίνηση προς τα δεξιά

	// Δημιουργούμε το vector των αντικειμένων, και προσθέτουμε αντικείμενα
	state->objects = vector_create(0, NULL);

	add_random_objects(state, APPLE, MIN_APPLES_NUM);
	add_random_objects(state, EAGLE, MIN_EAGLES_NUM);

	return state;
}

// Επιστρέφει τις βασικές πληροφορίες του παιχνιδιού στην κατάσταση state

StateInfo state_info(State state) {
	return &state->info;//epistrefei to info mesa apo to state struct
}

// Επιστρέφει μια λίστα με όλα τα αντικείμενα του παιχνιδιού στην κατάσταση state,
// των οποίων η θέση position βρίσκεται εντός του παραλληλογράμμου με πάνω αριστερή
// γωνία top_left και κάτω δεξιά bottom_right.

List state_objects(State state, Vector2 top_left, Vector2 bottom_right) {
	List so=list_create(NULL);//friaxnei ena list
	for (int i=0; i< vector_size(state->objects); i++){
		Object obj = malloc(sizeof(*obj));//ftiaxnei to object
		obj=vector_get_at(state->objects,i);//pernei to object sthn thesh i apo to vector
		if((obj->type == APPLE || obj->type == EAGLE) && top_left.x <= obj->position.x && top_left.y <= obj->position.y && bottom_right.x >= obj->position.x && bottom_right.y >= obj->position.x){
			//h if elenxei an to obj einai apple h eagle kai an einai entos toy orthogonioy
			list_insert_next(so,LIST_BOF,obj);//eisagei sthn so to obj
		}
	}

	return so;
}

// Ενημερώνει την κατάσταση state του παιχνιδιού μετά την πάροδο 1 frame.
// Το keys περιέχει τα πλήκτρα τα οποία ήταν πατημένα κατά το frame αυτό.

void state_update(State state, KeyState keys) {
	if(keys-> enter && state->info.game_over == true){
		state->info.game_over = false;
		return;
	}
	if(keys->p && state->info.playing== true){//an paththei to p tote analoga se ti katastash brisketai to game thn allazei katallhla
		state->info.paused = true;
		state->info.playing = false;
		return ;
	}else if (keys->p && state->info.playing== false){
		state->info.paused = false;
		state->info.playing = true;
		return ;
	}
	state->frame_counter++;
	if(keys->n && state->info.paused== true){// an to game einai paused kai paththei to n tote to frame counter gienete 1 gia na mpei mia fora sta parakato kai meta na allajei se 0 etsi wste na mhn jana mpei mexri na arxiisei to frame counter na metraei pali
		state->frame_counter=UPDATE_STATE_FRAMES;
	}
if(state->frame_counter==UPDATE_STATE_FRAMES){

		Vector2 head_pos= snake_head_pos(state->info.snake);
		Vector2 new_head_pos;
		if(keys->down && state->info.snake_direction != UP){//analoga me to poy prepei na kinhthei arxikopoiei to new head pos pros ayth thn kateythinsh
			new_head_pos = move_in_direction(head_pos, keys->down, SNAKE_SIZE);
		}else if(keys->up && state->info.snake_direction != DOWN){
			new_head_pos = move_in_direction(head_pos, keys->up, SNAKE_SIZE);
		}else if(keys->left && state->info.snake_direction != RIGHT){
			new_head_pos = move_in_direction(head_pos, keys->left, SNAKE_SIZE);
		}else if(keys->right && state->info.snake_direction != LEFT){
			new_head_pos = move_in_direction(head_pos, keys->right, SNAKE_SIZE);
		}else if(keys->down && state->info.snake_direction == UP){// an o xrhsths pataei na kinhthei pros thn antitheth kateythinsh apo aythn poy exei to snake tote synexizei na kinhte pros thn idia kateythinsh
			new_head_pos = move_in_direction(head_pos,state->info.snake_direction , SNAKE_SIZE);
		}else if(keys->up && state->info.snake_direction == DOWN){
			new_head_pos = move_in_direction(head_pos, state->info.snake_direction, SNAKE_SIZE);
		}else if(keys->left && state->info.snake_direction == RIGHT){
			new_head_pos = move_in_direction(head_pos, state->info.snake_direction, SNAKE_SIZE);
		}else if(keys->right && state->info.snake_direction == LEFT){
			new_head_pos = move_in_direction(head_pos, state->info.snake_direction, SNAKE_SIZE);
		}
		list_insert_next(state->info.snake,list_last(state->info.snake),create_vector(new_head_pos));
		list_remove_next(state->info.snake,LIST_BOF);
		state->frame_counter=0;
		return;
	}
	
	
	
}

// Καταστρέφει την κατάσταση state ελευθερώνοντας τη δεσμευμένη μνήμη.

//void state_destroy(State state) {
	// Προς υλοποίηση
//}
