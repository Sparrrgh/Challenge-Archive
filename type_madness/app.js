const express = require('express');
const qs = require('qs');
const fs = require('fs');

const app = express();
const PORT = 80;

// Parse various content types
app.use(express.json()); // For application/json
app.use(express.text({ type: 'text/*' })); // For text/* types
app.use(express.raw({ type: 'application/octet-stream' })); // For binary data


// Custom middleware to parse urlencoded with qs
app.use((req, res, next) => {
  if (req.is('application/x-www-form-urlencoded')) {
    let body = '';
    req.on('data', chunk => {
      body += chunk.toString();
    });
    req.on('end', () => {
      req.body = qs.parse(body);
      if (req.body.user && req.body.user.admin === true){
        let response = {"FLAG":process.env.FLAG, "result":req.body};
        res.json(response);
      } else{
        next(); 
      }
      
    });
  } else {
    next();
  }
});

app.post('/', (req, res) => {
  res.json(req.body);
});
app.get('/code', (req, res) => {
    fs.readFile('app.js', 'utf8', (err, data) => {
  if (err) {
    console.error(err);
    return;
  }
  res.sendFile('app.js', { root : __dirname});
});
});

app.listen(PORT, () => {
  console.log(`Server running on http://localhost:${PORT}`);
});