
#include <stdlib.h>
#include <stdio.h>
#include "../include/ADTVector.h"
#include "../include/ADTList.h"
#include "../include/state.h"
#include <math.h>


// Οι ολοκληρωμένες πληροφορίες της κατάστασης του παιχνιδιού.
// Ο τύπος State είναι pointer σε αυτό το struct, αλλά το ίδιο το struct
// δεν είναι ορατό στον χρήστη.

struct state {
	Vector objects;			// περιέχει στοιχεία Object (μήλα, αετοί)
	struct state_info info;	// Γενικές πληροφορίες για την κατάσταση του παιχνιδιού
	int frame_counter;		// Μετρητής frames
	bool game_over;      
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

//kanei thn leitoyrgia toy enter
static void enter(KeyState keys, State state){
	if(keys-> enter && state->game_over == true){//an paththei to enter kai to game exei teliwsei
		list_destroy(state->info.snake);//diagrafei to prohgoymeno snake
		state->info.snake = list_create(free);//ftiaxnei th lista toy snake kai to arxikopoiei sto shmeio (0,0)												// αυτόματη αποδέσμευση μνήμης
		list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){0, 0}));			// κεφάλι
		list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){-SNAKE_SIZE, 0}));// ουρά
	
		state->info.snake_direction = RIGHT;	// Αρχική κίνηση προς τα δεξιά
		state->game_over=false;//allazei to game over afoy twra jana jekinaei
		state->info.score = 0;//mhdenizei to score
	}	
	return;
}

//kanei thn leitoyrgia toy p
static void pause_unpause(KeyState keys, State state){
	if(keys->p && state->info.playing== true){//an paththei to p tote analoga se ti katastash brisketai to game thn allazei katallhla
		state->info.paused = true;
		state->info.playing = false;
		return ;
	}else if (keys->p && state->info.playing == false){
		state->info.paused = false;
		state->info.playing = true;
	}
	return;
}

//elenxei an yparxei katallhlh posotha apples kai eagles kai an einai ligotera prosthetei osa xreiazontai
static void min_eagles_apples(State state, Vector2 head_pos){
	int apples=0,eagles=0;
	double b,distance;
		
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
	
	if(eagles < MIN_EAGLES_NUM){//an exei ligotera prosthetei osa xreiazetai
		add_random_objects(state, EAGLE, MIN_EAGLES_NUM - eagles);
	}else if(apples < MIN_APPLES_NUM){
		add_random_objects(state, APPLE, MIN_APPLES_NUM - apples);
	}
	return;
}

//kanei thn leitoyrgia toy n
static void n_key(KeyState keys, State state){
	if(keys->n && state->info.paused == true){// an to game einai paused kai paththei to n tote to frame counter gienete update state frames gia na mpei mia sto komati poy kanei tis allges kai meta na allajei se 0 etsi wste na mhn jana mpei mexri na arxiisei to frame counter na metraei pali
		state->frame_counter=UPDATE_STATE_FRAMES;
	}
}

//allazei thn kateythinsh toy snake
static void change_direction(State state, KeyState keys){
	printf("snake direction %d\n",state->info.snake_direction);
	if(keys->up){
		printf("TRUE\n");
	}
	if(keys->up && state->info.snake_direction != DOWN){//analoga me to poy prepei na kinhthei arxikopoiei to new head pos pros ayth thn kateythinsh ean den einai antitheth apo to current snake direction
		state->info.snake_direction = UP;
		printf("MPHKE\n");
	}else if(keys->left && state->info.snake_direction != RIGHT){
		state->info.snake_direction = LEFT;
	}else if(keys->right && state->info.snake_direction != LEFT){
		state->info.snake_direction = RIGHT;
	}else if(keys->down && state->info.snake_direction != UP){
		state->info.snake_direction = DOWN;
	}
	return;
}

//metakinei to kefali toy snake
static void move_head(Vector2 new_head_pos, Vector2 head_pos, State state){
	new_head_pos=move_in_direction(head_pos,state->info.snake_direction , SNAKE_SIZE);//ginontai oi katalhles allages sth lista
	list_insert_next(state->info.snake,list_last(state->info.snake),create_vector(new_head_pos));
	return;
}

//koynaei ta eagles kai toys allazei thn kateythinsh
static void move_eagles(State state){
	for(int i = 0; i < vector_size(state->objects); i++){//prospelash twn objects
		Object obj = vector_get_at(state->objects,i);
		if(obj->type == EAGLE){//an einai eagle
			obj->position = move_in_direction(obj->position,obj->direction,EAGLE_SPEED);//kinhte pros thn lateythinsh toy
			
			if (randf(0, 1) < EAGLE_TURN_PROB) {//ena eagle exei 7% pithanothta na allajei kateythinsh
				obj->direction = randi(0, 3); 
			}
		}
		
	}
	return;
}

//allazei ola ta keys se false gia na diagrafoyn kinhseis poy exoyn idh paixtei
static void keys_false(KeyState keys){
	keys->down=false;
	keys->enter=false;
	keys->left = false;
	keys->n=false;
	keys->p=false;
	keys->right = false;
	keys->up = false;
	return;
}

//afairei to object sthn thesh pos apo ena vector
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

//elenxei tis sygroyseis
static void collisions(State state, Vector2 new_head_pos, int aflag){
	for(int i = 0; i < vector_size(state->objects); i++){//prospelash twn objects
		Object obj = vector_get_at(state->objects,i);
		for(int i =0; i<list_size(state->info.snake); i++){//prospenalash oloy toy snake
			ListNode node;
			if(i == 0){
				node = list_first(state->info.snake);
			}else{
				node = list_next(state->info.snake,node);
			}
			
			Vector2* snake_part = list_node_value(state->info.snake,node); 
			if(CheckCollisionCircles(*snake_part,SNAKE_SIZE/2,obj->position,EAGLE_SIZE/2) && obj->type == EAGLE){//elenxei an to komati i toy snake sigroystike me aeto
				state->game_over = true;
			}else if(CheckCollisionCircles(new_head_pos,SNAKE_SIZE/2,*snake_part,SNAKE_SIZE/2) && i != list_size(state->info.snake)-2){//elenxei an to komati i toy snake sigroystike me to kefali
				state->game_over = true;
			}
			
		}
		
		if(obj->type== APPLE && CheckCollisionCircles(new_head_pos, SNAKE_SIZE/2,obj->position, APPLE_SIZE/2 )){//an sigroystei me mhlo
			remove_object(state->objects,i);
			state->info.score++;
			aflag=1;
		}
	}
	
	if(aflag == 0){//an den sigroystei me mhlo tote afairei thn oyra apo to snake
		list_remove_next(state->info.snake,LIST_BOF);
	}
	return;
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
	state->game_over = false;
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
		Object obj=vector_get_at(state->objects,i);//pernei to object sthn thesh i apo to vector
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
	int counter =0;
	counter++;
	printf("counter %d\n",counter);
	Vector2 head_pos= snake_head_pos(state->info.snake);
	int aflag=0;
	Vector2 new_head_pos;
	enter(keys,state);//den doyleyei
	if(state->game_over == false){
		//elenxei an paththei to p kai analoga stamataei h jekinaei to game
		pause_unpause(keys,state);
	
		// elenxos gia aetoys kai mhla
		min_eagles_apples(state,head_pos);
	
		//kanei th leitoyrgia toy n
		n_key(keys,state);

		if(state->info.playing){//an to game den einai paused
			state->frame_counter++;//prosthetei kathe fora poy kaleite h update dhladh kathe ena frame
		}
		if(state->frame_counter == UPDATE_STATE_FRAMES-1 && (state->info.playing || (keys->n && state->info.paused)) && !state->game_over){
	
			// elenxos gia ta koympia allaghs ths kateythisnhs toy fidioy
			change_direction(state,keys);

			//metakinei to snake head_snake_size pros to snake_direction
			move_head(new_head_pos,head_pos,state);
	
			//kinish aetwn
			move_eagles(state);
			

			//sygroyseis me mhla kai aetoys
			collisions(state,new_head_pos,aflag);
			
			state->frame_counter=0;
			//meta apo kathe update kanei ola ta keys false
			keys_false(keys);
			printf("ta keys eginan false\n");
			
			
			
		}
	}

	return;
}

// Καταστρέφει την κατάσταση state ελευθερώνοντας τη δεσμευμένη μνήμη.

void state_destroy(State state) {
	list_destroy(state->info.snake);
	vector_destroy(state->objects);
	free(state);
}

