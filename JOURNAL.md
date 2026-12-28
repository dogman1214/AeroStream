# 10/23/2026: Initial setup and planning
So first I want to know what type of material the case shell is going to be. Swaying towards resin but I don't have a resin printer so sourcing it is going to be hella anoying. I want that translucent floating effect though, so has to be ultra dark resin. 
I'm going to use a transparent OLED display, someting like this but higher resolution: https://www.amazon.com/clp/B0B8N46G24

So its going to use an ESP32-wroom chip and some i2s DAC
I wanna use inspiration from this: https://www.google.com/search?q=sony+nw+e507&oq=sony+nw+e507&gs_lcrp=EgRlZGdlKgYIABBFGDkyBggAEEUYOTIHCAEQABiABDIHCAIQABiABDIHCAMQABiABDIHCAQQABiABDIHCAUQABiABDIICAYQABgWGB4yCAgHEAAYFhgeMggICBAAGBYYHtIBCDIwODFqMGo3qAIAsAIA&sourceid=chrome&source=chrome.ob&ie=UTF-8

And then, I'm prolly going to use a one-way mirror. So I need one way mirror film, and I have to design the case from that. But first, let's get teh PCB started.
This battery:  103040 Lithium-Polymer (LiPo) Battery Pack 
idk tho
<img width="659" height="672" alt="image" src="https://github.com/user-attachments/assets/b2f70d75-b39d-4fa9-ac92-ed0948901158" />

https://lapse.hackclub.com/timelapse/XvpUFCtiKgLS

**Total time spent: 1.25 hours**

# 11/10/2026: Some changes + schematic
So i want to change how the design works. Having a floating under-screen layout would be very hard and annoying to do, as well as expensive. BUT, if I sort of replicate the layout of the winamp screen, that would be realtively easier to do as well as still looking retro-stylish. Like, look at this: <img width="519" height="237" alt="image" src="https://github.com/user-attachments/assets/544eb950-3cd7-4c58-8f55-c8296caad476" />

of course, it won't be a full 1:1 copy due to copyright restrictions and everything, but you get the gist of it.
So then I'm continuing to work on the schematic. 
So, I worked on the schematic. I added resistors to the SUBc, connected like the Ap2112k voltasge regulator, wired the battery (its just  apin), programmed at 500mA discharge. added a load sharing circuit osoi that you can operate while charging. Decided we r going to use a esp32 n16r8. So we isolated the PSSRAM pins. I added the MicrfoSD card, and im planning to use the CIrrus CS43131 DAC because it gives good audio quality while not being a power hungry moster. Also relatively affordable at $18, which is concerning in mas production.
<img width="1577" height="1069" alt="image" src="https://github.com/user-attachments/assets/adc81582-c30a-4fda-8250-38d500689d25" />

https://lapse.hackclub.com/timelapse/q2PGdiHObc6c
https://lapse.hackclub.com/timelapse/f0RfLnmQCNTE
**Total time spent: 3 hours**

# 12/21/2026: Continuing the PCB

So I continued the PCB. I added the C43131 DAC, after some considerable scouring online for the footprint and symbols, then starting working on wiring it up. It needed a lot of capacitors, but I'm contemplating on wheterh to use x5r, x7r, or soome other capacitors. I want something compact enough to fit inside an MP3 player.
<img width="2082" height="1164" alt="image" src="https://github.com/user-attachments/assets/32fff7fb-cdd5-459e-b575-92727c1253a0" />

https://lapse.hackclub.com/timelapse/tLN8cdnVNMRl
https://lapse.hackclub.com/timelapse/0KHevGiSIfT6

**Total time spent: 2.2 hours**

# 12/22/2026: Working on Schematic
Got some good progress chugging in here. Got DAC Power Architecture and RESET control potentially working. Added a clock via a quartz crystal. So setup up 1.8v to 3.3v level stranslation, wired the headphon e output via 3.5mm jack, Added a display interface. Added the controls and all via a GPIO expander as well. Good progres. nice.
<img width="1440" height="1149" alt="image" src="https://github.com/user-attachments/assets/e791a0f5-085f-461b-b2ed-86fe71e01926" />
https://lapse.hackclub.com/timelapse/9kiu6NJ7w0i2
**Total time spent: 2.6 hours**

# 12/24/2026: Finished Shematic, working on PCB.
I (hopefully) finished wiring up the schematic. I forgot that I hadd to have RST and BOOT pins since it was an esp32 and I had to program it, so I added that, with the plans of it b eing a small recessed or hidden switch which is only visible when you open the case of the device. I added the battery monitoring, fixedd the proper wiring and everything for power and charging, and cleaned up the schematics. Like one issue was that the Q1 mosfet was swapped around so I had to fix it so the proper ldfow of curent went from Battery to VSYS_RAW not the opposite which would be... disastrous.
<img width="1889" height="540" alt="image" src="https://github.com/user-attachments/assets/1b3e01dc-9d32-48a9-b21c-0467693984a0" />
Yeah so ERC shows 0 errors and hella warnings which is good(?)
FUH I did realize that I have to assign footprints before we get started on the PCB. So there's that. Huss huss huss or something idk.
lmao wtf is this mess sorting it out in PCB will be hell.
<img width="1321" height="603" alt="image" src="https://github.com/user-attachments/assets/8171347a-79f0-499d-b4eb-0d9d9ff89b0a" />
So I was assigning the footprints it was all jolly and everything, but then I realized that I didn't know what footprint to use for a latching illuminated pushbutton swich. So I started searching up models online, but there wasn't anything for the constraints I needed. Argh, so I decided to drop the illuminated part and updated the schematic according to that. I'll just use non-illuminated pushbutton switches. 
And while deciding to which switches n all, I encountered the conundrum about where the HELL i'll place these. I'll have to choose the correct sizes. The buttosn will all have to be the same height, the regular pushbuttons,latching swithc, and screen n everything. While fo rthe top of the mp3 plaeyer the volume buttons and thier latching thing for power will have to be same height. ARGHGHGHGH. Wait though, I will 3d print like switch caps for all of them,s o i can adjust for them during tghe 3d model... so yeah.

but WAIT! I had my DAC INT pulling a 1v8 port in the audio controller to 3v3, which will damage it. So I routed U6's extra 1v8 port into there. So U1 will get a clean 3v3 signal while U5 will be dealing with 1.8v.
And then for the battery voltage divider I realized that having it hooked up straight ot the battery will constantly leak voltage, so instead I hooked it up to VSYS. Re-labeled the TVS diodes to be bidirectional just in case.
And then and then I added capacitors to 3v3 to smoothen out any voltage spikes without browning out 3v3.
I did a billion tiny repairs like that that i"m too lazy to mention.
Very cursed, like wth is this: 😭 <img width="905" height="465" alt="image" src="https://github.com/user-attachments/assets/b814ca11-3ab2-47ef-9a15-46261ad9007e" />
Im tweaking theres still a billion problems to fix I bet I cannNOT trust my work I gotta verify whatber I did...
<img width="1808" height="1237" alt="image" src="https://github.com/user-attachments/assets/5faa1e81-0c45-4de0-9eac-4c279df016d2" />
Spent my whole day on this bs
https://lapse.hackclub.com/timelapse/LB3c6kiIiu5-
https://lapse.hackclub.com/timelapse/wGDYcMhH87-T
**Total time spent: 5.3 hours**

# 12/25/2026: Merry Christmas
Im just dubughging even more. i realized tyhat the aduio jack didn't really have a proper plug ind etection technology that was isolated, so i just removed detection capability because who even needs it? I fixed some other mistakes and well and lets go to pcb now!
Alright now on the pcb. hella mess how will i sort ts 😭
<img width="1471" height="965" alt="image" src="https://github.com/user-attachments/assets/743ab908-312c-4b78-a108-f1e746071e29" />
Ah chuggin allong
<img width="1363" height="834" alt="image" src="https://github.com/user-attachments/assets/ee8bc6f6-91cb-4699-aa7c-bbb42d37fe9b" />
https://lapse.hackclub.com/timelapse/qgWaXfiRkD9H
**Total time spent: 2.7 hours**

# 12/26/2026: Working on PCB
So Im continuing to work on the pcb. One thing I do note is that the PCB layout and routing directly determine the audio quality of the IEM. 
sooo... I think the pcb is done. i don't really know what to say about my progress. I just placed things in places and then wired the routes later. I did a very aesthetic layout, which I hope doesn't  compromize audiop quality. I added like 4 layers cuz no way im doin allat with just front n back. So 2 lays just full of ground n shi so like proper ground. and I added hella ground vias b ecause I heard abnout liuke signal wash or something I might be tweaking so liek that. Its 11:41pm im really tired i don wanna write  no more...
<img width="1555" height="900" alt="image" src="https://github.com/user-attachments/assets/01d3b6f8-e520-4854-b13a-290913dbd2c1" />
**Total time spent: 4.9 hours**

# 12/27/2026: Working on ironing the PCB out
So I finished routing and everything. But there were plenty of DRC violations and all. I started doing this at 9pm and it's 12am right now. and I freaking forgot to record. So basically what happened was that there were like ~240 DRC errors, most of them being the constraints and everything. So I did a lot of remapping. Especially around the CS34131 (I think... whatver the audio chip is called), it was really cramped so there were many things to fix. I had to keep in mind like the width and everything of the tracks, like a 3v3 and VBUS had to be ~0.5mm. This is all so that there isn't no interference or anything and no backwash or anmything. Just to preserve the best audio quality.  I added more vias and rearranged them some, especially paying attention to the grund. One important change I frogot to mention earlier is my swap to the ESP32-se-WROOM 1u. I chose 1u instead of normal wroom, still being n16r8, because I didn't really need the antenna. So it was just taking up unnecessary space. More things is like I rearranged some of the capacitors to give room to sdpace around the controllers, because space is just so cramped on this mp3 player. I want it to be the size of around a credit card, and maximum 3cm thick. So ja.<img width="1665" height="973" alt="Screenshot 2026-12-28 001326" src="https://github.com/user-attachments/assets/2c5cda31-4fa3-48fa-a685-63cebcd8e756" />

IM so sorry but I do remember I was working 9-12, but I didn't record so I don't have a specific time.
<img width="236" height="87" alt="image" src="https://github.com/user-attachments/assets/a671f29e-4b86-4a07-8f72-1fcaddb043a5" />

**Total time spent: 3 hours**
