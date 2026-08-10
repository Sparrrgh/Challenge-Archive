# Type Madness
| Release Date     | Category      |
| ------------- | ------------- |
| 23/01/2026 | Web |

## Original description
```md
I'm trying to create an admin account, this should only need simple requests, right?
It's a **true** headscratcher...

They gave me this command, but it doesn't seem to work
curl -X POST http://ip/ -H "Content-Type: application/json" -d '{"user":[{"username":"TestCSRF","firstName":"CSRF","lastName":"CSRF","email":"csrf@asd.it","password":"secret","admin":true,"emailVerified":false}]}'

Can you help me check out my code?
http://ip/code
```

## Description
Challenge created for a talk given at the internal conference I organize Secure Network.

Its creation was sparked from a failed CSRF exploit, which then turned into a [blogpost](https://blog.sparrrgh.me/web/2026/02/18/csrfing_qs.html) when I figured out how to exploit the qs parser.

The objective of the challenge is not to replicate the whole exploit chain explained during the talk, but invite the public to figure out how to trigger the parsing for the creation of a **true** bool in the Expressjs internal representation of the request.

<u>Note: The qs parser can be quite fragile, it was noticed that extensive fuzzing of the endpoint may crash the application. I did not care enough to fix this and is left as-is.</u>

## How to run
The challenge was designed to use the latest libaries at the time. The bug exploited was fixed in qs version **6.15.0**. To run the challenge successfully you should use a version prior to that one.

`sudo node --env-file=env app.js`

