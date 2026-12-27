
#ifndef NODE_H
#define NODE_H

typedef char conf[4][4];

struct noeud {
    conf m;
    int g;
    int h;
    double cout;
    struct noeud *pere;
};

#endif
