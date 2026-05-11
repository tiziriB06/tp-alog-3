#include <stdlib.h>
#include <assert.h>

#include "skiplist.h"
#include "rng.h"

typedef struct s_Node Node;


typedef struct s_Link {
	struct s_Node *next;
	struct s_Node *prev;
}Link ; 

 struct s_Node {
	int value;
	int level; 
	Link links[];
};


struct s_SkipList{
	int nb_levels;
	RNG rng;
	Node *sentinel;
	unsigned int size;
};

SkipList* skiplist_create(int nb_levels) {
	SkipList *d = malloc(sizeof(SkipList) + sizeof(Node) + nb_levels* sizeof(Link));
	assert(d);
	d-> nb_levels = nb_levels;
	d->size = 0 ; 
	d->rng = rng_initialize(0, nb_levels);
	Node *s = (Node*)(d+1);
	s->level = nb_levels;
	for(int i = 0 ; i < nb_levels ; i++){
		s->links[i].next = s;
		s->links[i].prev = s;
	}
	d->sentinel = s;
	return d;
}

void skiplist_delete(SkipList** d) {
	if(!*d) return ;  
	Node *current = (*d)->sentinel->links[0].next; 
	while(current != (*d)->sentinel){
     Node *tmp = current->links[0].next; 
	 free(current);
	 current = tmp;
	}
	free(*d);
	*d = NULL;
}


unsigned int skiplist_size(const SkipList* d){
	return d->size;
}

int skiplist_at(const SkipList* d, unsigned int i){
	assert( i < d->size);
	Node *current = d->sentinel->links[0].next;
	for (unsigned int j=0 ; j < i ; j++){
		current = current->links[0].next;
	}
	return current-> value;
}


void skiplist_map(const SkipList* d, ScanOperator f, void *environment){
	if(!d) return ; 
	Node *current = d->sentinel->links[0].next;
	while(current != d->sentinel){
		f(current->value , environment);
          current = current->links[0].next;
	}
}

SkipList* skiplist_insert(SkipList* d, int value) {
	Node *tab[d->nb_levels];
	Node *current = d->sentinel;

	for(int i = d-> nb_levels-1 ; i >= 0 ;i--){
		while(current->links[i].next != d->sentinel && current->links[i].next->value < value ){
			current = current->links[i].next;
		}
		tab[i] = current;
	}

	if(current->links[0].next != d->sentinel && current->links[0].next->value == value){
       return d;
	}

	 int level = rng_get_value(&d->rng) +1;

	 Node *new = malloc(sizeof(Node) + level* sizeof(Link));
	  assert(new);
	  new->value =value;
	  new->level= level;

	  for(int i=0 ; i< level ; i++){
		new->links[i].next = tab[i]->links[i].next;
		tab[i]->links[i].next->links[i].prev = new;
		tab[i]->links[i].next = new;
		new->links[i].prev = tab[i];
	  }
		d->size++;
		return d;
}


bool skiplist_search(const SkipList* d, int value, unsigned int *nb_operations){
	*nb_operations = 0;
	Node *current=d->sentinel;

	for(int i = d->nb_levels-1; i >= 0 ; i--){
		while(current->links[i].next != d->sentinel &&
			 current->links[i].next->value < value){
				current=current->links[i].next;
				(*nb_operations)++;
		}
		if(current->links[i].next != d->sentinel &&
		current->links[i].next->value == value){
         (*nb_operations)++;
		 return true;
		}

	}
	return false;
}