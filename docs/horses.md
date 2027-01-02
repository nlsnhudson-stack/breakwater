# Horses and riding

Follow the player's stick through the pace, the hoofs on the ground and then the body above them. Studio owns the coat, speeds, jump and headbutt; movements are worked out in code.

- Start: native/horse.inc:ride native/horse.inc:strike_ native/horse_pose.inc:feet native/horse_pose.inc:solve native/horse_model.inc native/horse_settings.inc horse/shape.mjs:follow horses.mjs horse-panel.mjs
- Match: horse* horse/* library/horse*
- Find: horse gallop trot headbutt
- Related: controls people maps sound
- Engine: horse controller menu
- Also: people sound
- Tests: horse

A horse never breaks things by running through them: walls stop it. R2 headbutts a hole the size of horse and rider. Two rows of blows clear what stands just inside, and brush lets light scraps under 150 grams of mass give way. Without both, a sofa leg left standing blocked the hole.

A hoof on the ground stays exactly where it landed and the leg is solved to reach it, so nothing slides. Hoof sounds start when that hoof lands, never from a timer. Gaits are walk, trot, canter and gallop, blended by speed.

Field horses are the old block horses found by their part (World::horsePart). Each is sunk out of sight and a proper one stands there.

horse/shape.mjs is the sculpt and horse/bake.mjs makes native/run/horse.bin, which is not kept in Git. Studio, make-game and tests make it again when the sculpt changes. Skin weights in follow caused the worst faults: the chin hung from the neck, and belly skin below 80 cm swung with the forelegs as a purple flap. tests/horse.test.mjs guards both.

Rider hands: turn the goal back through each share of the back's lean. One tilt at the hip left the fists behind the reins at a gallop. The planted-hand solver in figures.inc throws elbows out, so do not use it here.

Look at the pictures from the horse check in motion order, from the side and ends, before changing a pose.
