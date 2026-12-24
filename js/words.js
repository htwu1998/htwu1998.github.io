// Everything Nick says, and every link. Edit here.
const LINKS={linkedin:['LinkedIn','https://www.linkedin.com/in/htwu98'],github:['GitHub','https://github.com/htwu1998'],mail:['htwu1998@gmail.com','mailto:htwu1998@gmail.com'],bight:['Play Big Bight','https://htwu1998.github.io/big-bight/'],bite:['Read the report','https://htwu1998.github.io/bite-report/'],peek:["Play Don't Peek",'https://htwu1998.github.io/dont-peek/']};
// Places to visit. ob: the object; c and rad: what the camera looks at and how wide; tap: the size of the touch target.
const STOPS={
 desk:{ob:'desk',c:[.0,1.12,.05],rad:.60,pitch:.30,yaw:.0,tap:[[0,1.45,-.1,.62],[.3,.8,.3,.6]],ev:'nick',name:'My desk',text:"I manage data science at Realtor.com and lead analytics for Realtor.com+. I came up through analytics engineering.",links:['linkedin','github']},
 mail:{ob:'mail',c:[0,.50,.05],rad:.31,pitch:.26,yaw:.35,tap:[[0,.6,0,.34]],ev:'mail',name:'Say hi',text:"Work, fishing or cats. I read all of it.",links:['mail','linkedin']},
 nori:{ob:'nori',c:[-.03,.44,.05],rad:.36,pitch:.24,yaw:-.1,tap:[[0,.42,0,.42]],ev:'nori',name:'Nori',text:"The biggest of the three. This is Nori's planet, and I just work here.",photo:'art/nori.jpg'},
 lychee:{ob:'desk',c:[-.80,1.36,.25],rad:.21,pitch:.24,yaw:-.12,tap:[[-.83,1.36,.22,.32]],ev:'lychee',name:'Lychee',text:"The Siamese, 暹罗猫. Sits on my desk and reviews everything I type.",photo:'art/lychee.jpg'},
 pudding:{ob:'pack',c:[.02,.48,.05],rad:.31,pitch:.24,yaw:-.1,tap:[[0,.55,.05,.42]],ev:'pudding',name:'Pudding',text:"The smaller ragdoll. Already packed for the next hike.",photo:'art/pudding.jpg'},
 boat:{ob:'boat',c:[-.08,.25,0],rad:.50,pitch:.30,yaw:-.25,tap:[[0,.22,0,.44],[-.4,.3,.05,.2]],ev:'boat',name:'Big Bight',text:"A fishing game set around California's islands.",links:['bight']},
 light:{ob:'light',c:[0,.66,0],rad:.42,pitch:.22,yaw:.55,tap:[[0,.3,0,.28],[0,.8,0,.28],[0,1.2,0,.24]],ev:'light',name:'Bite Report',text:"It scores fishing conditions at nine Southern California islands, using NOAA data.",links:['bite'],live:true},
 oven:{ob:'oven',c:[0,.42,.05],rad:.42,pitch:.26,yaw:.12,tap:[[0,.42,0,.44]],ev:'oven',name:"Don't Peek",text:"A short game about why calling an A/B test early fools you. Keep the oven door shut.",links:['peek']},
 brick:{ob:'brick',c:[.02,.18,.06],rad:.40,pitch:.36,yaw:.25,tap:[[0,.22,0,.40],[.4,.08,.24,.2]],ev:'brick',name:'Rainy day builds',text:"Legos, mostly. Please don't sneeze."},
 tent:{ob:'tent',c:[.10,.16,.14],rad:.44,pitch:.30,yaw:.30,tap:[[0,.16,0,.36],[.4,.1,.38,.2]],ev:'tent',name:'Trail days',text:"Water, map, snacks. And Pudding, if the pack zips."},
 beach:{ob:'beach',c:[.02,.42,.0],rad:.50,pitch:.22,yaw:.10,tap:[[0,.35,0,.36],[.36,.4,0,.26],[-.3,.4,0,.2]],ev:'beach',name:'Hawaii',text:"The view did the work.",photo:'art/hawaii.jpg'},
 city:{ob:'city',c:[.04,.28,.08],rad:.66,pitch:.26,yaw:.0,tap:[[0,.35,0,.42],[-.25,.18,.08,.24],[.25,.18,.08,.24]],ev:'city',name:'Los Angeles',text:"Home. The ocean on one side, the mountains on the other."}};
const TOUR=['desk','oven','boat','light','brick','city','beach','tent','nori','lychee','pudding','mail'];
// Small surprises. at: object and spot; say: one line each time.
const EXTRAS=[
 {ob:'whale',p:[0,.08,0],r:.46,node:'WHALE',ev:'whale',say:["There it blows.","It comes up when it feels like it."]},
 {ob:'fish',p:[0,0,0],r:.42,node:'FISH',ev:'fish',say:["Yellowtail! Of course the rod is on the boat."]},
 {ob:'plane',p:[0,0,0],r:.42,node:'PLANE',ev:'plane',say:["Barrel roll. Seat belts, please.","Where to next?"]},
 {ob:'ice',p:[-.04,.3,.02],r:.36,node:'PENG',ev:'ice',say:["You found the south pole.","The scarf was a gift."]},
 {ob:'wheel',p:[0,.47,0],r:.40,ev:'wheel',say:["One more time around."]},
 {ob:'truck',p:[-.03,.22,0],r:.28,ev:'truck',say:["Two al pastor, please."]},
 {ob:'volc',p:[0,.25,0],r:.36,ev:'volc',say:["Mostly asleep."]},
 {ob:'buoy',p:[0,.15,0],r:.26,node:'BUOY',ev:'buoy',say:["Buoys like this one feed the Bite Report."]}];
const HINT='Drag to spin. Tap anything.';
