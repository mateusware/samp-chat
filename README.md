# samp-chat

Check the status to see if the server chat is active and if the player's chat status is active.
```pawn
stock bool:Chat_Server();
stock bool:Chat_Player(playerid);
```

Enable and disable server chat and player chat.
```pawn
stock Chat_Toggle();
stock Chat_TogglePlayer(playerid);
```

Clear the chat (don't use it too often).
```pawn
stock Chat_ClearPlayer(playerid);
stock Chat_ClearServer();
```

Send a message regardless of whether General Chat (or the specific player's chat) is disabled.
```pawn
stock Chat_SendPlayerMessage(playerid, color, const message[]);
stock Chat_SendMessage(color, const message[]);
```
