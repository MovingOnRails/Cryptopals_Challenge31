from flask import Flask, request

app = Flask(__name__)

@app.route('/test', methods=['GET'])
def test_endpoint():
    filename = request.args.get('file')
    signature = request.args.get('signature')
    test = request.args.get('test')

    print(test)
    if test == None:
        print("test is None")

    if filename != None:
        return f'Success! {filename}', 200
    else:
        return f'Success!'

if __name__ == '__main__':
    app.run(port=9000)
