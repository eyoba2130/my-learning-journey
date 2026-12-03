import express from 'express';
import mysqlRoutes from './mysql.routes.js';
import chromaDbRoutes from './chroma-db.routes.js';
// Top-level router that groups every storage backend under /api
export const mainRouter = express.Router();

// Each backend demonstrates the same RAG flow with a different vector store:
mainRouter.use('/mysql', mysqlRoutes); // brute-force search in MySQL (JSON column)
// mainRouter.use('/chroma-db', chromaDbRoutes); // local/self-hosted vector DB
mainRouter.use('/chroma-db', chromaDbRoutes); // local/self-hosted vector DB
// mainRouter.use('/pinecone', pineconeRoutes); // managed cloud vector DB

