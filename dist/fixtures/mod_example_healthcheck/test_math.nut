dofile("mod/scripts/mods/example_healthcheck/logic.nut");
if(::ExampleAdd(2,3)!=5) throw "addition"; print("PASS addition\n");
if(::ExampleClamp(-1)!=0 || ::ExampleClamp(101)!=100 || ::ExampleClamp(50)!=50) throw "clamp"; print("PASS clamp\n");
