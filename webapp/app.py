from flask import Flask, request

app = Flask(__name__)

@app.route('/test', methods=['GET'])
def test_endpoint():
    filename = request.args.get('file')
    signature = request.args.get('signature')

    return f'Success! {filename}', 200

if __name__ == '__main__':
    app.run(port=9000)
