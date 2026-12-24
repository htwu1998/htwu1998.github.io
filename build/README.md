# How the planet is made

Everything on the planet is sculpted in code as distance fields, then turned into a light 3D model.

- `scene.h`: the sculptures, where each one stands, and the lights that come on at night
- `mesh.c`: turns the sculptures into triangles and bakes in the soft shading
- `pack.mjs`: slims the result down and writes `../js/world.js`

To rebuild it (about 10 minutes on two cores):

```
npm install meshoptimizer
gcc -O3 -march=native -ffast-math -fopenmp mesh.c -o mesh -lm
./mesh world.bin 1.0
node --max-old-space-size=6000 pack.mjs world.bin ../js/world.js 1
```

The words and links on the page are in `../js/words.js`, and need no rebuild.
