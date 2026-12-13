/* Educational order matching demo. All prices in integer ticks; no real trades. */
#define MAX_PRICE 100000
#define MAX_ORDERS 4096
#define MAX_IDS 100000
#define MAX_TRADES MAX_ORDERS
static int head[2][MAX_PRICE+1], tail[2][MAX_PRICE+1];
static int best[2], lookup[MAX_IDS+1], next_id, free_head, active, trade_count, remaining;
static struct Order {int id,side,price,qty,next,prev;} orders[MAX_ORDERS+1];
static struct Trade {int taker,maker,price,qty;} trades[MAX_TRADES];
static int crosses(int side,int limit,int market,int p){return p && (market || (side==0 ? p<=limit : p>=limit));}
static void update_best(int side){int p=best[side]; if(side==0){while(p>0 && !head[side][p]) --p;}else{while(p>0 && p<=MAX_PRICE && !head[side][p]) ++p;if(p>MAX_PRICE)p=0;}best[side]=p;}
void reset(void){for(int s=0;s<2;s++){best[s]=0;for(int p=0;p<=MAX_PRICE;p++)head[s][p]=tail[s][p]=0;}for(int i=0;i<=MAX_IDS;i++)lookup[i]=0;for(int i=1;i<=MAX_ORDERS;i++)orders[i].next=i==MAX_ORDERS?0:i+1;next_id=1;free_head=1;active=0;trade_count=0;remaining=0;}
static void remove_order(int i){struct Order *o=&orders[i];int s=o->side,p=o->price;if(o->prev)orders[o->prev].next=o->next;else head[s][p]=o->next;if(o->next)orders[o->next].prev=o->prev;else tail[s][p]=o->prev;lookup[o->id]=0;o->next=free_head;free_head=i;active--;if(best[s]==p && !head[s][p])update_best(s);}
static void rest(int id,int s,int p,int q){int i=free_head;free_head=orders[i].next;orders[i]=(struct Order){id,s,p,q,0,tail[s][p]};if(tail[s][p])orders[tail[s][p]].next=i;else head[s][p]=i;tail[s][p]=i;lookup[id]=i;active++;if(!best[s] || (s==0?p>best[s]:p<best[s]))best[s]=p;}
int submit(int side,int price,int qty,int market){trade_count=0;remaining=0;if(side<0||side>1||qty<=0||qty>100000||(!market&&(price<1||price>MAX_PRICE))||next_id>MAX_IDS)return 0;if(!market&&!free_head){int other=1-side;if(!crosses(side,price,market,best[other]))return 0;int q=qty, will_free=0;for(int p=best[other];p>=1&&p<=MAX_PRICE&&crosses(side,price,market,p)&&q>0;p+=other?1:-1){for(int i=head[other][p];i&&q>0;i=orders[i].next){if(q>=orders[i].qty)will_free=1;q-=orders[i].qty;}}if(q>0&&!will_free)return 0;}int id=next_id++,other=1-side;while(qty&&crosses(side,price,market,best[other])){int p=best[other],i=head[other][p];struct Order *o=&orders[i];int fill=qty<o->qty?qty:o->qty;trades[trade_count++]=(struct Trade){id,o->id,p,fill};qty-=fill;o->qty-=fill;if(!o->qty)remove_order(i);}if(qty&&!market)rest(id,side,price,qty);remaining=qty;return id;}
int cancel(int id){trade_count=0;remaining=0;if(id<1||id>MAX_IDS||!lookup[id])return 0;remove_order(lookup[id]);return 1;}
int best_price(int s){return best[s];}
int next_price(int s,int p){if(!p)return 0;for(p+=s?1:-1;p>0&&p<=MAX_PRICE;p+=s?1:-1)if(head[s][p])return p;return 0;}
int level_qty(int s,int p){int q=0;for(int i=head[s][p];i;i=orders[i].next)q+=orders[i].qty;return q;}
int level_count(int s,int p){int n=0;for(int i=head[s][p];i;i=orders[i].next)n++;return n;}
int level_id(int s,int p,int n){int i=head[s][p];while(i&&n-->0)i=orders[i].next;return i?orders[i].id:0;}
int get_active(void){return active;} int get_remaining(void){return remaining;} int get_trade_count(void){return trade_count;}
int trade_field(int i,int f){struct Trade t=trades[i];return f==0?t.taker:f==1?t.maker:f==2?t.price:t.qty;}
