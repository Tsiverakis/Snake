//////////////////////////////////////////////////////////////////
//
// Test για το state.h module
//
//////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <math.h>
#include "acutest.h"
#include "ADTVector.h"			// Απλή βιβλιοθήκη για unit testing

#include "state.h"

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

// Ελέγχει την ισότητα δύο διανυσμάτων
static bool vec2_equal(Vector2 a, Vector2 b) {
	return double_equal(a.x, b.x) && double_equal(a.y, b.y);
}

// Επιστρέφει τη θέση του κεφαλιού του φιδιού
static Vector2 snake_head_pos(State state) {
	List snake = state_info(state)->snake;
	return *(Vector2*)list_node_value(snake, list_last(snake));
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
	//{ "test_state_update", test_state_update },
	{ "test_state_objects", test_state_objects },

	{ NULL, NULL } // τερματίζουμε τη λίστα με NULL
};
