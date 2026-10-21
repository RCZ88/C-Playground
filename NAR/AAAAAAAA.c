#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>
#include "LL.cpp"


typedef struct {
	char *name;
	int price;
	int stock;
}Product;

static  LinkedList **itemNameHash;
static const int hashTableCap = 9999;
static Product **products;
static int productCount = 0;

static Product **cart;
static int cartAmount = 0;
static Product **itemPurchased;
static int itemPurchasedAmount = 0;

static int stringToInt(char *string){
	int len = strlen(string);
	int power = len;
	int num = 0;
	for(int i = 0; i<len; i++){
		int curInt = string[i] + '0';
		num += curInt *  pow(10, power);
	}
	return num;
}

Product **loadFile(char *filename, char split){
	FILE *f = fopen(filename, "r");
	
	char buffer [1000];
	
	fwrite(buffer, 0, f);
	
	int i =0;
	int j = 0;
	int k = 0;
	Product **product = calloc(100, sizeof(Product*));
	char *name;
	int price; 
	int stock;
	
	int len = 0;
	char temp[105];
	
	while(buffer[i] != '\0'){
		if(buffer[i] == '#'){
			while(buffer[i] != '\n'){
				i++;
			}
			i++;
			continue;
		}
		if(buffer[i] == '\n'){
			product[j++] = (Product){
				.name = name,
				.price = price,
				.stock = stock,
			};
			i++;
			k = 0;
			continue;
		}
		if(buffer[i] == split){
			temp[len+1] = '\0';
			switch(k){
				case 0:
					strcpy(name, temp);
					len = 0;
					break;
				case 1:
					price = stringToInt(temp);
					len =0;
					break;
				case 2:
					stock = stringToInt(temp);
					break;
			}
			j = 0;
			k++;
		}
		temp[j] = buffer[i];
	}
	return product;
}

char *productToString(Product product){
	char tempStr[300];
	sprintf(tempStr, "%s | Price: %d P | Stock: %d", product.name, product.price, product.stock);
	return tempStr;
}


void printProducts(Product **products, int count){
	printf("PRODUCT LIST:");
	
	for(int i = 0; i<count; i++){
		printf("%s\n", productToString(*product[i]));
	}
}

unsigned long hashString(const char *str){
	
	return str[0] - 'A';
}

Product *searchProduct(char *prodName, Product **products){
	int hash = hashString(prodName);
	
	LinkedList *nPtr = itemNameHash[hash];
	if(nPtr == NULL){
		return NULL;
	}
	
	if(nPtr->tail == nPtr->head){
		return products[nPtr->tail->val];
	}
	
	Node *ptr = nPtr->head;
	while(strcmp(products[ptr->val]->name, prodName)){
		ptr = ptr->front;
	}
	return products[ptr->val];
}

void addProduct(Product *product, Product **products){
	int hash = hashString(product->name);
	products[productCount] = product;
	
	
	if(itemNameHash[hash] == NULL){
		itemHashName[hash] = initLinkedList(productCount);
		return;
	}
	
	Node *newNode = initNode(productCount);
	itemNameHash[hash]->tail->front = newNode;
	newNode->back = itemNameHash[hash]->tail;
}


void printMenu(char **navs, int count){
	for(int i = 0; i<count; i++){
		printf("%s\n", navs[i]);
	}
}


void viewProduct(){
	printProducts(products, productCount);
	
	
	char *input;
	
	Product *p = NULL;
	while(p == NULL){
		printf("type product name to move to cart (0 to exit):");
		scanf("%s", input);
		if(input[0] == '0' && strlen(input) == 1){
			return;
		}
		p = searchProduct(input, products);
		if(p == NULL){
			printf("Product %s not Found!", input);
		}
	}
	int quantity = -1;
	while(quantity == -1 && quantity > p->stock){
		print("Enter Quantity: ");
		scanf("%d", &quantity);
		if(quantity > p->stock){
			printf("not enoug hs tock!\n Available: %d", p->stock);
		}
	}
	
	Product *product = searchProduct(p->name, cart);
	if(product == NULL){
		Product *item = &(Product){
		.name = p->name,
		.price = p->price,
		.stock = quantity,
		};
		addProduct(item, cart);
	}else{
		product->stock += quantity;
	}
	
	printf("Moved %d x %s to cart!", quantity, p->name);
}

void viewCart(){
	
	for(int i = 0; i<cartAmount; i++){
		Product *p = cart[i];
		printf("%s | price: %d | qty: %d | subtotal: %d P", p->name, p->price, p->stock | p->price * p->stock);
	}
	
	char *menus[] = {""};
	for(int i = 0 ; i < 4; i++){
		printf("%d. %s", i, menus[i]);
	}
}

void viewItemPurchased(){
	
}

int main(){
	products = calloc(1000, sizeof(Product*));
	itemNameHash = calloc(26, sizeof(LinkedList*));
	
	loadFile("product.dat", ';');
	char *opt[] = {"1. View Product", "2. View Cart", 
		"3. View Order History", "4. View Item Purchased", 
		"5. Top up money", "6. Exit"};
	
	int input = -1;
	while(input != 6){
		printMenu(&opt[0], 6);
		while(input > 6 || input < 1){
			printf("Choose: ");
			scanf("%d", &input);
		}
		
		switch(input){
			case 1:
				viewProducts();
			case 2:
				viewCart();	
		}
	}
	
	return 0;
}
