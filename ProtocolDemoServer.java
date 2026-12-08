import java.io.*;
import java.net.*;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.util.*;
import java.util.concurrent.*;

public class ProtocolDemoServer {

    private static final int PORT = 8080;
    private static final ExecutorService pool =
            Executors.newCachedThreadPool();

    public static void main(String[] args) throws IOException {

        try (ServerSocket server = new ServerSocket(PORT)) {

            System.out.println("==================================");
            System.out.println("     JAVA HTTP DEMO SERVER");
            System.out.println("==================================");
            System.out.println("Server started on port " + PORT);
            System.out.println("Open Firefox: http://localhost:8080/");
            System.out.println("Press Ctrl+C to stop the server.");

            while (true) {
                Socket client = server.accept();
                pool.submit(() -> handleClient(client));
            }

        } finally {
            pool.shutdown();
        }
    }

    private static void handleClient(Socket client) {

        try (client;
             BufferedReader in = new BufferedReader(
                     new InputStreamReader(
                             client.getInputStream(),
                             StandardCharsets.ISO_8859_1));
             OutputStream out = client.getOutputStream()) {

            client.setSoTimeout(10000);

            boolean keepAlive = false;

            while (true) {

                String requestLine = in.readLine();

                if (requestLine == null) {
                    break;
                }

                if (requestLine.isBlank()) {
                    continue;
                }

                System.out.println("\n==================================");
                System.out.println("REQUEST: " + requestLine);

                String[] parts = requestLine.trim().split("\\s+");

                if (parts.length != 3) {
                    sendResponse(out, "HTTP/1.1",
                            "400 Bad Request",
                            "<h1>400 Bad Request</h1>",
                            false, false);
                    break;
                }

                String method = parts[0];
                String path = parts[1];
                String version = parts[2];

                // Read request headers
                Map<String, String> headers = new TreeMap<>(
                        String.CASE_INSENSITIVE_ORDER);

                String line;

                while ((line = in.readLine()) != null
                        && !line.isEmpty()) {

                    System.out.println(line);

                    int colon = line.indexOf(':');

                    if (colon > 0) {
                        headers.put(
                                line.substring(0, colon).trim(),
                                line.substring(colon + 1).trim()
                        );
                    }
                }

                // Determine connection behaviour
                String connection = headers.getOrDefault(
                        "Connection", "").toLowerCase();

                if (version.equals("HTTP/1.1")) {
                    keepAlive = !connection.equals("close");
                } else if (version.equals("HTTP/1.0")) {
                    keepAlive = connection.equals("keep-alive");
                } else {
                    keepAlive = false;
                }

                String status;
                String body;

                // Validate HTTP version
                if (!version.equals("HTTP/1.0")
                        && !version.equals("HTTP/1.1")) {

                    status = "505 HTTP Version Not Supported";
                    body = "<h1>505 HTTP Version Not Supported</h1>";

                    keepAlive = false;

                } else if (!method.equals("GET")
                        && !method.equals("HEAD")) {

                    status = "405 Method Not Allowed";
                    body = "<h1>405 Method Not Allowed</h1>";

                } else {

                    switch (path) {

                        case "/":
                            status = "200 OK";

                            body = """
                                    <!DOCTYPE html>
                                    <html>
                                    <head>
                                        <title>HTTP Protocol Demo</title>
                                    </head>
                                    <body>
                                        <h1>Java HTTP Demo Server</h1>

                                        <h2>HTTP Information</h2>
                                        <p>HTTP Version: %s</p>
                                        <p>Server Time: %s</p>

                                        <h2>Success Responses</h2>
                                        <a href="/success">200 OK</a><br>
                                        <a href="/created">201 Created</a><br>
                                        <a href="/no-content">204 No Content</a><br>
                                        <a href="/redirect">301 Redirect</a><br>

                                        <h2>Error Responses</h2>
                                        <a href="/badrequest">400 Bad Request</a><br>
                                        <a href="/unauthorized">401 Unauthorized</a><br>
                                        <a href="/forbidden">403 Forbidden</a><br>
                                        <a href="/notfound">404 Not Found</a><br>
                                        <a href="/method">405 Method Not Allowed</a><br>
                                        <a href="/error">500 Internal Server Error</a><br>
                                        <a href="/notimplemented">501 Not Implemented</a><br>
                                    </body>
                                    </html>
                                    """.formatted(
                                    version, LocalDateTime.now());

                            break;

                        case "/success":
                            status = "200 OK";
                            body = "<h1>200 OK</h1>"
                                    + "<p>Request successful.</p>";
                            break;

                        case "/created":
                            status = "201 Created";
                            body = "<h1>201 Created</h1>"
                                    + "<p>Resource created successfully.</p>";
                            break;

                        case "/no-content":
                            status = "204 No Content";
                            body = "";
                            break;

                        case "/redirect":
                            sendRedirect(out, version, keepAlive);
                            if (!keepAlive) {
                                return;
                            }
                            continue;

                        case "/badrequest":
                            status = "400 Bad Request";
                            body = "<h1>400 Bad Request</h1>";
                            break;

                        case "/unauthorized":
                            status = "401 Unauthorized";
                            body = "<h1>401 Unauthorized</h1>";
                            break;

                        case "/forbidden":
                            status = "403 Forbidden";
                            body = "<h1>403 Forbidden</h1>";
                            break;

                        case "/notfound":
                            status = "404 Not Found";
                            body = "<h1>404 Not Found</h1>"
                                    + "<p>Resource not found.</p>";
                            break;

                        case "/method":
                            status = "405 Method Not Allowed";
                            body = "<h1>405 Method Not Allowed</h1>";
                            break;

                        case "/error":
                            status = "500 Internal Server Error";
                            body = "<h1>500 Internal Server Error</h1>"
                                    + "<p>Something went wrong on the server.</p>";
                            break;

                        case "/notimplemented":
                            status = "501 Not Implemented";
                            body = "<h1>501 Not Implemented</h1>";
                            break;

                        default:
                            status = "404 Not Found";
                            body = "<h1>404 Not Found</h1>"
                                    + "<p>The requested resource does not exist.</p>";
                            break;
                    }
                }

                System.out.println("RESPONSE: " + status);

                boolean isHead = method.equals("HEAD");

                sendResponse(out, version, status,
                        body, keepAlive, isHead);

                // HTTP/1.0 closes by default.
                // HTTP/1.1 remains open by default.
                if (!keepAlive) {
                    break;
                }
            }

        } catch (SocketTimeoutException e) {
            System.out.println("Client connection timed out.");

        } catch (IOException e) {
            System.out.println("Connection error: " + e.getMessage());
        }
    }

    private static void sendResponse(
            OutputStream out,
            String version,
            String status,
            String body,
            boolean keepAlive,
            boolean isHead) throws IOException {

        byte[] data = body.getBytes(StandardCharsets.UTF_8);

        String connectionHeader = keepAlive
                ? "Connection: keep-alive\r\n"
                : "Connection: close\r\n";

        String headers =
                version + " " + status + "\r\n"
                + "Content-Type: text/html; charset=UTF-8\r\n"
                + "Content-Length: " + data.length + "\r\n"
                + connectionHeader
                + "\r\n";

        out.write(headers.getBytes(StandardCharsets.ISO_8859_1));

        // HEAD and 204 responses must not contain a response body.
        if (!isHead && !status.startsWith("204 ")) {
            out.write(data);
        }

        out.flush();

        System.out.println("Response Headers:");
        System.out.print(headers);
        System.out.println("Connection: "
                + (keepAlive ? "Persistent" : "Non-Persistent"));
    }

    private static void sendRedirect(
            OutputStream out,
            String version,
            boolean keepAlive) throws IOException {

        String connectionHeader = keepAlive
                ? "Connection: keep-alive\r\n"
                : "Connection: close\r\n";

        String response =
                version + " 301 Moved Permanently\r\n"
                + "Location: /success\r\n"
                + "Content-Length: 0\r\n"
                + connectionHeader
                + "\r\n";

        out.write(response.getBytes(StandardCharsets.ISO_8859_1));
        out.flush();

        System.out.println("RESPONSE: 301 Moved Permanently");
        System.out.println("Location: /success");
    }
}